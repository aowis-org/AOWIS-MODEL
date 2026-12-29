"""Render the questionnaire for water engineers as a Word document.

Used by tools/generate_standard.py. It needs no Word library, and its output is
always the same for the same input, so that --check can compare the files.
"""
import io
import re
import zipfile
from xml.sax.saxutils import escape

COLOR = '1F5C7A'
SHADE = 'EAF2F6'
PAGE_WIDTH = 9638  # Text width in twentieths of a point: A4 with 2 cm margins.

NAMESPACES = (
    'xmlns:w="http://schemas.openxmlformats.org/wordprocessingml/2006/main" '
    'xmlns:r="http://schemas.openxmlformats.org/officeDocument/2006/relationships" '
    'xmlns:w14="http://schemas.microsoft.com/office/word/2010/wordml" '
    'xmlns:mc="http://schemas.openxmlformats.org/markup-compatibility/2006" '
    'mc:Ignorable="w14"')
XML = '<?xml version="1.0" encoding="UTF-8" standalone="yes"?>\n'

CONTENT_TYPES = XML + '''<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">
<Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/>
<Default Extension="xml" ContentType="application/xml"/>
<Override PartName="/word/document.xml" ContentType="application/vnd.openxmlformats-officedocument.wordprocessingml.document.main+xml"/>
<Override PartName="/word/styles.xml" ContentType="application/vnd.openxmlformats-officedocument.wordprocessingml.styles+xml"/>
<Override PartName="/word/footer1.xml" ContentType="application/vnd.openxmlformats-officedocument.wordprocessingml.footer+xml"/>
</Types>'''
RELATIONSHIPS = XML + '''<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">
<Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument" Target="word/document.xml"/>
</Relationships>'''
DOCUMENT_RELATIONSHIPS = XML + '''<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">
<Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/styles" Target="styles.xml"/>
<Relationship Id="rId2" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/footer" Target="footer1.xml"/>
</Relationships>'''


def heading_style(name, title, size, level, before, after):
    return (f'<w:style w:type="paragraph" w:styleId="{name}"><w:name w:val="{title}"/>'
            '<w:basedOn w:val="Normal"/><w:next w:val="Normal"/><w:qFormat/><w:pPr>'
            f'<w:keepNext/><w:spacing w:before="{before}" w:after="{after}"/>'
            f'<w:outlineLvl w:val="{level}"/></w:pPr><w:rPr><w:b/>'
            f'<w:color w:val="{COLOR}"/><w:sz w:val="{size}"/></w:rPr></w:style>')


STYLES = (
    XML + f'<w:styles {NAMESPACES}><w:docDefaults><w:rPrDefault><w:rPr>'
    '<w:rFonts w:ascii="Calibri" w:hAnsi="Calibri" w:eastAsia="Calibri" w:cs="Calibri"/>'
    '<w:sz w:val="21"/><w:lang w:val="en-GB"/></w:rPr></w:rPrDefault><w:pPrDefault><w:pPr>'
    '<w:spacing w:after="100" w:line="264" w:lineRule="auto"/></w:pPr></w:pPrDefault>'
    '</w:docDefaults><w:style w:type="paragraph" w:default="1" w:styleId="Normal">'
    '<w:name w:val="Normal"/><w:qFormat/></w:style>'
    + heading_style('Heading1', 'heading 1', 32, 0, 320, 100)
    + heading_style('Heading2', 'heading 2', 25, 1, 280, 60)
    + '</w:styles>')
FOOTER = (
    XML + f'<w:ftr {NAMESPACES}><w:p><w:pPr><w:jc w:val="right"/></w:pPr>'
    '<w:r><w:t xml:space="preserve">AOWIS questionnaire, page </w:t></w:r>'
    '<w:fldSimple w:instr=" PAGE "><w:r><w:t>1</w:t></w:r></w:fldSimple></w:p></w:ftr>')


def run(text, bold=False, color=None, superscript=False):
    style = '<w:b/>' if bold else ''
    if color:
        style += f'<w:color w:val="{color}"/>'
    if superscript:
        style += '<w:vertAlign w:val="superscript"/>'
    return (f'<w:r><w:rPr>{style}</w:rPr>'
            f'<w:t xml:space="preserve">{escape(text)}</w:t></w:r>')


def rich(text, **style):
    """Plain text from the YAML files with its formulas and units typeset."""
    text = text.replace('sqrt(', '√(')
    text = re.sub(r'\bm2\b', 'm²', text)
    text = re.sub(r'\bm3\b', 'm³', text)
    parts = re.split(r'\^\(([^()]+)\)', text)
    return ''.join(run(part, superscript=index % 2 == 1, **style)
                   for index, part in enumerate(parts) if part)


def paragraph(*runs, style=None, keep_next=False, new_page=False, after=None):
    settings = f'<w:pStyle w:val="{style}"/>' if style else ''
    settings += '<w:keepNext/>' if keep_next else ''
    settings += '<w:pageBreakBefore/>' if new_page else ''
    settings += f'<w:spacing w:after="{after}"/>' if after is not None else ''
    return f'<w:p><w:pPr>{settings}</w:pPr>{"".join(runs)}</w:p>'


def checkbox(label):
    """A box that Word and LibreOffice tick on a click, followed by its label."""
    return (
        '<w:sdt><w:sdtPr><w14:checkbox><w14:checked w14:val="0"/>'
        '<w14:checkedState w14:val="2612" w14:font="MS Gothic"/>'
        '<w14:uncheckedState w14:val="2610" w14:font="MS Gothic"/></w14:checkbox></w:sdtPr>'
        '<w:sdtContent><w:r><w:rPr><w:rFonts w:ascii="MS Gothic" w:hAnsi="MS Gothic" '
        'w:eastAsia="MS Gothic" w:hint="eastAsia"/></w:rPr><w:t>☐</w:t></w:r>'
        '</w:sdtContent></w:sdt>' + run(f' {label}      '))


def table(rows, widths, header=False, minimum_height=0):
    """Rows of cells. A cell is a list of runs; the first column is a label."""
    borders = ''.join(
        f'<w:{side} w:val="single" w:sz="4" w:space="0" w:color="A9BCC6"/>'
        for side in ('top', 'left', 'bottom', 'right', 'insideH', 'insideV'))
    text = (f'<w:tbl><w:tblPr><w:tblW w:w="{sum(widths)}" w:type="dxa"/>'
            f'<w:tblBorders>{borders}</w:tblBorders><w:tblLayout w:type="fixed"/>'
            '<w:tblCellMar><w:top w:w="50" w:type="dxa"/><w:left w:w="90" w:type="dxa"/>'
            '<w:bottom w:w="50" w:type="dxa"/><w:right w:w="90" w:type="dxa"/>'
            '</w:tblCellMar></w:tblPr><w:tblGrid>'
            + ''.join(f'<w:gridCol w:w="{width}"/>' for width in widths) + '</w:tblGrid>')
    for index, row in enumerate(rows):
        is_header = header and index == 0
        text += '<w:tr><w:trPr><w:cantSplit/>'
        if minimum_height and not is_header:
            text += f'<w:trHeight w:val="{minimum_height}" w:hRule="atLeast"/>'
        text += ('<w:tblHeader/>' if is_header else '') + '</w:trPr>'
        for column, (cell, width) in enumerate(zip(row, widths)):
            shaded = is_header or (not header and column == 0)
            shade = f'<w:shd w:val="clear" w:color="auto" w:fill="{SHADE}"/>' if shaded else ''
            text += (f'<w:tc><w:tcPr><w:tcW w:w="{width}" w:type="dxa"/>{shade}</w:tcPr>'
                     + paragraph(*cell, after=0) + '</w:tc>')
        text += '</w:tr>'
    return text + '</w:tbl>'


def sentence(text):
    return text if text.endswith('.') else text + '.'


def term(quantity):
    return quantity['id'].replace('_', ' ').capitalize()


def unit_symbol(quantity):
    symbol = re.search(r'\((.*)\)$', quantity.get('unit_name', ''))
    return symbol.group(1) if symbol else 'none'


def meaning(quantity):
    parts = [quantity['definition']]
    if 'reference' in quantity:
        parts.append(f'Measured from: {quantity["reference"]}')
    if 'sign' in quantity:
        parts.append(quantity['sign'])
    return ' '.join(sentence(part) for part in parts)


def introduction(has_definitions):
    parts = 'Part A asks a few questions. '
    if has_definitions:
        parts += 'Part B lists definitions to check. '
    return ''.join((
        paragraph(run('Questions for water engineers'), style='Heading1'),
        paragraph(run(
            'AOWIS is an open project that develops standards and software for planning '
            'and operating water supply and drainage systems. Before we fix the terms and '
            'units it uses, we would like to know whether they match the way you work.')),
        paragraph(run(
            parts + 'Please answer only what belongs to your field and skip the rest. '
            'Short notes are fine. When you are done, send this file back to the person '
            'you got it from. Thank you for your help!')),
        paragraph(run(
            'The suggestions and definitions were drafted with the help of an AI and have '
            'not been checked by an engineer yet, so please correct whatever is wrong. We '
            'may publish your answers in the AOWIS standard, together with your role.')),
        table([
            [[run('Your role and type of organisation', bold=True)], []],
            [[run('Country', bold=True)], []],
            [[run('Name (optional)', bold=True)], []],
            [[run('May we publish your name as a reviewer?', bold=True)],
             [checkbox('Yes'), checkbox('No')]],
        ], (3600, PAGE_WIDTH - 3600), minimum_height=400)))


def question_section(number, question):
    def labelled(label, text, **style):
        return paragraph(run(label + ' ', bold=True, color=COLOR), rich(text, **style),
                         keep_next=True)

    text = paragraph(run(f'{number}. {question["title"]} '),
                     run(f'({question["id"]})', color='7F8F98'), style='Heading2')
    text += paragraph(rich(question['question'], bold=True), keep_next=True)
    if 'example' in question:
        text += labelled('Example:', question['example'])
    text += labelled('Our suggestion:', question['provisional'])
    text += labelled('Why:', question['reason'])
    text += paragraph(checkbox('I agree'), checkbox('I would do it differently'),
                      checkbox('Not my field'), keep_next=True)
    return text + table([[[run('Your answer or comment', bold=True)], []]],
                        (2200, PAGE_WIDTH - 2200), minimum_height=1000)


def definition_section(title, quantities, question_numbers):
    rows = [[[run(name, bold=True)] for name in
             ('Term', 'Unit', 'Meaning', 'Your correction')]]
    for quantity in quantities:
        text = meaning(quantity)
        for question in quantity.get('review_questions', []):
            if question in question_numbers:
                text += f' See question {question_numbers[question]}.'
        rows.append([[run(term(quantity))], [run(unit_symbol(quantity))],
                     [rich(text)], []])
    return (paragraph(run(title), style='Heading2')
            + paragraph(checkbox('I checked this group'), keep_next=True)
            + table(rows, (2150, 1050, 3738, 2700), header=True))


def render_questionnaire(categories, quantities, questions):
    """Return the .docx file with the open questions and unchecked definitions."""
    asked = [entry for entry in questions
             if entry['audience'] == 'engineers' and entry['status'] == 'open']
    unchecked = [entry for entry in quantities if entry.get('ai_drafted')]
    question_numbers = {entry['id']: number
                        for number, entry in enumerate(asked, start=1)}
    body = introduction(bool(unchecked))
    body += paragraph(run('Part A: Questions'), style='Heading1')
    for question in asked:
        body += question_section(question_numbers[question['id']], question)
    if unchecked:
        body += paragraph(run('Part B: Definitions'), style='Heading1', new_page=True)
        body += paragraph(run(
            'Are these meanings and units right, and are the terms the ones you would use? '
            'Please tick each group you have checked, and write a correction only where '
            'something is wrong or unclear.'))
        for category, title in categories.items():
            entries = [entry for entry in unchecked if entry['category'] == category]
            if entries:
                body += definition_section(title.removesuffix(' Quantities'), entries,
                                           question_numbers)
    body += paragraph(run('Anything else?'), style='Heading1')
    body += paragraph(run('Is an important term missing, or would you name something '
                          'differently?'), keep_next=True)
    body += table([[[run('Your comment', bold=True)], []]],
                  (2200, PAGE_WIDTH - 2200), minimum_height=1400)
    body += paragraph(after=0)  # Word needs a paragraph after a table.
    document = (
        XML + f'<w:document {NAMESPACES}><w:body>{body}<w:sectPr>'
        '<w:footerReference w:type="default" r:id="rId2"/>'
        '<w:pgSz w:w="11906" w:h="16838"/><w:pgMar w:top="1134" w:right="1134" '
        'w:bottom="1134" w:left="1134" w:header="567" w:footer="567" w:gutter="0"/>'
        '</w:sectPr></w:body></w:document>')

    output = io.BytesIO()
    # Fixed times and no compression: zlib versions compress differently.
    with zipfile.ZipFile(output, 'w', zipfile.ZIP_STORED) as archive:
        for name, content in (
                ('[Content_Types].xml', CONTENT_TYPES),
                ('_rels/.rels', RELATIONSHIPS),
                ('word/document.xml', document),
                ('word/_rels/document.xml.rels', DOCUMENT_RELATIONSHIPS),
                ('word/styles.xml', STYLES),
                ('word/footer1.xml', FOOTER)):
            info = zipfile.ZipInfo(name, date_time=(1980, 1, 1, 0, 0, 0))
            info.create_system = 3
            archive.writestr(info, content.encode('utf-8'))
    return output.getvalue()
