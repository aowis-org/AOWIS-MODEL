#!/usr/bin/env python3
"""Generate the C++ registry, wiki tables and JSON from the AOWIS standard.

Reads standard/quantities.yaml and standard/requirements.yaml and writes:
- include/aowis/model/units/canonical_registry.h: every quantity listed in
  unit_profile.h, in that order, because conversion.h requires both lists to
  match. Quantities that the C++ model does not use yet are left out;
- standard/generated/wiki/*.wiki: one page per quantity table and per
  requirement group;
- standard/generated/*.json: the same content for other software.

The wiki and JSON output contain only entries with the status "published". An
entry cannot be published while it is marked ai_drafted.

With --check, nothing is written. The run fails if a generated file is missing,
outdated or no longer needed.

Requires PyYAML.
"""
import argparse
import json
import pathlib
import re
import sys

try:
    import yaml
except ImportError:
    yaml = None

EXIT_MISSING_YAML = 77  # CTest reports this exit code as a skipped test.

REGISTRY = 'include/aowis/model/units/canonical_registry.h'
UNIT_PROFILE = 'include/aowis/model/units/unit_profile.h'
QUANTITIES = 'standard/quantities.yaml'
REQUIREMENTS = 'standard/requirements.yaml'
GENERATED = 'standard/generated'

STATUSES = {'draft', 'published'}
TEXT = str
NUMBER = (int, float)
QUANTITY_REQUIRED = {
    'id': TEXT, 'unit': TEXT, 'suffix': TEXT, 'category': TEXT,
    'definition': TEXT, 'status': TEXT, 'since': TEXT,
}
QUANTITY_OPTIONAL = {
    'unit_name': TEXT, 'usage': TEXT, 'source': TEXT, 'sign': TEXT,
    'reference': TEXT, 'swmm': TEXT, 'open_question': TEXT,
    'minimum': NUMBER, 'maximum': NUMBER,
    'exclusive_minimum': NUMBER, 'exclusive_maximum': NUMBER,
    'ai_drafted': bool, 'missing_on_wiki': bool,
}
REQUIREMENT_REQUIRED = {
    'id': TEXT, 'group': TEXT, 'levels': list, 'status': TEXT, 'text': TEXT,
}
REQUIREMENT_OPTIONAL = {'ai_drafted': bool}
QUANTITY_JSON_FIELDS = (
    'id', 'unit', 'unit_name', 'suffix', 'category', 'definition', 'usage',
    'source', 'since')

# The part of UCUM that AOWIS uses. Extend these lists for further units.
UCUM_PREFIXES = ('', 'n', 'u', 'm', 'c', 'd', 'k', 'M', 'G')
UCUM_METRIC = {'m', 'g', 's', 'L', 'mol', 'Pa', 'W', 'J', 'N', 'Hz', 'A', 'V',
               'Ohm', 'F', 'S', 'K', 'Cel'}
UCUM_NON_METRIC = {'%', 'deg', 'min', 'h', 'd', 'a'}

KEYWORDS = re.compile(r'\b(MUST NOT|MUST|SHOULD NOT|SHOULD|MAY)\b')


class StandardError(Exception):
    """The standard's source files contain errors."""


def is_ucum_unit(unit):
    if unit == '1':
        return True
    if re.search(r'\s', unit) or not re.fullmatch(
            r'/?[^/.()]+([/.]([^/.()]+|\([^/.()]+(\.[^/.()]+)*\)))*', unit):
        return False
    for part in re.findall(r'[^/.()]+', unit):
        if re.fullmatch(r'[1-9]\d*', part):
            continue
        symbol = re.fullmatch(r'([A-Za-z%]+)(-?[1-9]\d*)?', part)
        if not symbol:
            return False
        name = symbol.group(1)
        if name not in UCUM_NON_METRIC and not any(
                name.startswith(prefix) and name[len(prefix):] in UCUM_METRIC
                for prefix in UCUM_PREFIXES):
            return False
    return True


def suffix_for(unit):
    if unit == '1':
        return ''
    if unit == '%':
        return 'percent'
    text = re.sub(r'\((\d+)\.', r'\1', unit).replace(')', '')
    text = text.replace('/', '_per_').replace('.', '_').lstrip('_')
    return text.lower()


def check_fields(entry, label, required, optional, errors):
    """Return whether all required fields exist and every field is valid."""
    if not isinstance(entry, dict):
        errors.append(f'{label}: must be a list of fields')
        return False
    valid = True
    for name in required:
        if name not in entry:
            errors.append(f'{label}: missing field "{name}"')
            valid = False
    for name, value in entry.items():
        expected = required.get(name, optional.get(name))
        if expected is None:
            errors.append(f'{label}: unknown field "{name}"')
            valid = False
        elif not isinstance(value, expected) or (
                isinstance(value, bool) and expected is not bool):
            errors.append(f'{label}: field "{name}" has the wrong type')
            valid = False
        elif isinstance(value, str) and name != 'suffix' and not value.strip():
            errors.append(f'{label}: field "{name}" is empty')
            valid = False
    return valid


def check_status(entry, label, errors):
    if entry['status'] not in STATUSES:
        errors.append(f'{label}: status must be draft or published')
    elif entry['status'] == 'published':
        for name in ('ai_drafted', 'missing_on_wiki'):
            if entry.get(name):
                errors.append(f'{label}: remove {name} before publishing')


def check_unique(entries, errors):
    seen = set()
    for entry in entries:
        if entry['id'] in seen:
            errors.append(f'{entry["id"]}: duplicate id')
        seen.add(entry['id'])


def check_quantities(data, errors):
    categories = data.get('categories') or {}
    quantities = data.get('quantities') or []
    complete = []
    for index, entry in enumerate(quantities):
        label = entry.get('id') if isinstance(entry, dict) else None
        label = label or f'quantity number {index + 1}'
        if check_fields(entry, label, QUANTITY_REQUIRED, QUANTITY_OPTIONAL, errors):
            complete.append(entry)
    check_unique(complete, errors)
    for entry in complete:
        label = entry['id']
        check_status(entry, label, errors)
        if not re.fullmatch(r'[a-z][a-z0-9_]*', label):
            errors.append(f'{label}: id must use lower case letters, digits and _')
        if entry['category'] not in categories:
            errors.append(f'{label}: unknown category "{entry["category"]}"')
        if not is_ucum_unit(entry['unit']):
            errors.append(f'{label}: "{entry["unit"]}" is not a known UCUM unit')
            continue
        # A qualifier may follow the unit, for example mm2_per_m_head.
        suffix = suffix_for(entry['unit'])
        if entry['suffix'] != suffix and not (
                suffix and entry['suffix'].startswith(suffix + '_')):
            errors.append(f'{label}: suffix must be "{suffix}"')
        if entry['unit'] != '1' and 'unit_name' not in entry:
            errors.append(f'{label}: missing field "unit_name"')
        for bound in ('minimum', 'maximum'):
            if bound in entry and f'exclusive_{bound}' in entry:
                errors.append(f'{label}: use either {bound} or exclusive_{bound}')
        low = entry.get('minimum', entry.get('exclusive_minimum'))
        high = entry.get('maximum', entry.get('exclusive_maximum'))
        if low is not None and high is not None and low >= high:
            errors.append(f'{label}: the minimum must be below the maximum')
    return categories, complete


def check_requirements(data, errors):
    groups = data.get('groups') or []
    complete_groups = [
        group for group in groups
        if check_fields(group, 'requirement group',
                        {'id': TEXT, 'subject': TEXT, 'wiki_page': TEXT}, {}, errors)]
    check_unique(complete_groups, errors)
    group_ids = {group['id'] for group in complete_groups}
    complete = []
    for index, entry in enumerate(data.get('requirements') or []):
        label = entry.get('id') if isinstance(entry, dict) else None
        label = label or f'requirement number {index + 1}'
        if check_fields(entry, label, REQUIREMENT_REQUIRED, REQUIREMENT_OPTIONAL,
                        errors):
            complete.append(entry)
    check_unique(complete, errors)
    for entry in complete:
        label = entry['id']
        check_status(entry, label, errors)
        if entry['group'] not in group_ids:
            errors.append(f'{label}: unknown group "{entry["group"]}"')
        if not re.fullmatch(re.escape(entry['group']) + r'-\d{3}', label):
            errors.append(f'{label}: id must be the group and three digits')
        levels = list(dict.fromkeys(KEYWORDS.findall(entry['text'])))
        if entry['levels'] != levels:
            errors.append(f'{label}: levels must be [{", ".join(levels)}]')
    return complete_groups, complete


def cpp_quantity_ids(profile):
    return re.findall(r'UnitField\{"[^"]*",\s*"([^"]+)"', profile)


def render_registry(quantities, ids, errors):
    units = {entry['id']: entry['unit'] for entry in quantities}
    if not ids:
        errors.append(f'{UNIT_PROFILE}: no quantities found')
    for name in ids:
        if name not in units:
            errors.append(f'{name}: used in {UNIT_PROFILE}, missing in {QUANTITIES}')
    entries = '\n'.join(
        f'    CanonicalQuantity{{"{name}", "{units[name]}"}},'
        for name in ids if name in units)
    return f'''#ifndef AOWIS_MODEL_UNITS_CANONICAL_REGISTRY_H
#define AOWIS_MODEL_UNITS_CANONICAL_REGISTRY_H

// Generated by tools/generate_standard.py from standard/quantities.yaml.
// Do not edit this file.

#include <array>
#include <string_view>

// Authoritative AOWIS quantity identifiers and canonical UCUM unit identifiers.
// Presentation profiles and alternative unit choices belong to the GUI.
namespace aowis::units
{{
struct CanonicalQuantity
{{
    std::string_view quantity;
    std::string_view unit;
}};

inline constexpr std::array canonical_quantities = {{
{entries}
}};

[[nodiscard]] constexpr std::string_view canonicalUnit(std::string_view quantity) noexcept
{{
    for (const CanonicalQuantity &entry : canonical_quantities) {{
        if (entry.quantity == quantity)
            return entry.unit;
    }}
    return {{}};
}}
}} // namespace aowis::units

#endif // AOWIS_MODEL_UNITS_CANONICAL_REGISTRY_H
'''


def wiki_notice(source):
    return (f'<noinclude>Generated from {source} in AOWIS-MODEL. '
            'Do not edit this page.</noinclude>\n')


def wiki_cell(text):
    return text.replace('|', '{{!}}')


def render_quantity_table(entries):
    # Tables that hold only dimensionless quantities need no unit column.
    show_unit_name = any(entry['unit'] != '1' for entry in entries)
    columns = ['Measurement Quantity Identifier', 'Definition']
    if show_unit_name:
        columns.append('Canonical Unit')
    columns += ['UCUM Identifier', 'AOWIS Identifier Suffix',
                'AOWIS Model / EPANET Mapping']
    lines = ['{| class="wikitable"', '! ' + ' !! '.join(columns)]
    for entry in entries:
        usage = wiki_cell(entry.get('usage', ''))
        if 'source' in entry:
            usage += f'<ref>{wiki_cell(entry["source"])}</ref>'
        cells = [f'<code>{entry["id"]}</code>', wiki_cell(entry['definition'])]
        if show_unit_name:
            cells.append(wiki_cell(entry.get('unit_name', 'dimensionless')))
        cells += [
            f'<code>{entry["unit"]}</code>',
            f'<code>{entry["suffix"]}</code>' if entry['suffix'] else 'none',
            usage]
        lines += ['|-', ('| ' + ' || '.join(cells)).rstrip()]
    lines.append('|}')
    return wiki_notice(QUANTITIES) + '\n'.join(lines) + '\n'


def render_requirements(entries):
    text = '\n\n'.join(f'{entry["id"]}: {entry["text"]}' for entry in entries)
    return wiki_notice(REQUIREMENTS) + f'<pre>\n{text}\n</pre>\n'


def render_json(content):
    return json.dumps(content, ensure_ascii=False, indent=2) + '\n'


def published(entries):
    return [entry for entry in entries if entry['status'] == 'published']


def load_yaml(path):
    try:
        data = yaml.safe_load(path.read_text(encoding='utf-8'))
    except yaml.YAMLError as error:
        raise StandardError(f'{path.name}: {error}') from error
    if not isinstance(data, dict) or data.get('schema_version') != 1:
        raise StandardError(f'{path.name}: schema_version must be 1')
    return data


def generate(root):
    """Return the content of every generated file by its path in the repository."""
    errors = []
    categories, quantities = check_quantities(load_yaml(root / QUANTITIES), errors)
    groups, requirements = check_requirements(load_yaml(root / REQUIREMENTS), errors)
    ids = cpp_quantity_ids((root / UNIT_PROFILE).read_text(encoding='utf-8'))
    files = {REGISTRY: render_registry(quantities, ids, errors)}
    if errors:
        raise StandardError('\n'.join(errors))

    quantities = published(quantities)
    requirements = published(requirements)
    for category in categories:
        entries = [entry for entry in quantities if entry['category'] == category]
        if entries:
            files[f'{GENERATED}/wiki/{category}.wiki'] = render_quantity_table(entries)
    for group in groups:
        entries = [entry for entry in requirements if entry['group'] == group['id']]
        if entries:
            files[f'{GENERATED}/wiki/{group["id"]}.wiki'] = render_requirements(entries)

    files[f'{GENERATED}/quantities.json'] = render_json({
        'schema_version': 1,
        'license': 'Apache-2.0',
        'categories': categories,
        'quantities': [
            {name: entry[name] for name in QUANTITY_JSON_FIELDS if name in entry}
            for entry in quantities],
    })
    files[f'{GENERATED}/requirements.json'] = render_json({
        'schema_version': 1,
        'license': 'CC-BY-4.0',
        'attribution': 'AOWIS, https://aowis.org',
        'groups': groups,
        'requirements': [
            {name: entry[name] for name in ('id', 'group', 'levels', 'text')}
            for entry in requirements],
    })
    return files


def obsolete_files(root, files):
    folder = root / GENERATED
    paths = [*folder.glob('*.json'), *folder.glob('wiki/*.wiki')]
    names = {path.relative_to(root).as_posix() for path in paths}
    return sorted(names - set(files))


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    parser.add_argument('root', nargs='?', type=pathlib.Path,
                        default=pathlib.Path(__file__).resolve().parent.parent,
                        help='repository folder (default: the one of this script)')
    parser.add_argument('--check', action='store_true',
                        help='only check that the generated files are up to date')
    arguments = parser.parse_args()
    if yaml is None:
        print('PyYAML is not installed (python3-yaml or pip install pyyaml).',
              file=sys.stderr)
        return EXIT_MISSING_YAML

    root = arguments.root
    try:
        files = generate(root)
    except StandardError as error:
        print(error, file=sys.stderr)
        return 1

    changed = [
        name for name, content in files.items()
        if not (root / name).is_file()
        or (root / name).read_text(encoding='utf-8') != content]
    obsolete = obsolete_files(root, files)
    if arguments.check:
        for name in changed:
            print(f'Outdated: {name}', file=sys.stderr)
        for name in obsolete:
            print(f'No longer needed: {name}', file=sys.stderr)
        if changed or obsolete:
            print('Run tools/generate_standard.py.', file=sys.stderr)
            return 1
        print(f'{len(files)} generated files are up to date.')
        return 0

    # Unchanged files keep their timestamps, so nothing is rebuilt needlessly.
    for name in changed:
        (root / name).parent.mkdir(parents=True, exist_ok=True)
        (root / name).write_text(files[name], encoding='utf-8')
        print(f'Wrote {name}')
    for name in obsolete:
        (root / name).unlink()
        print(f'Removed {name}')
    if not changed and not obsolete:
        print('Everything is up to date.')
    return 0


if __name__ == '__main__':
    sys.exit(main())
