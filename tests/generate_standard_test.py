#!/usr/bin/env python3
"""Check the committed output of tools/generate_standard.py and its validation."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import zipfile

EXIT_MISSING_YAML = 77
SOURCES = (
    'standard/quantities.yaml',
    'standard/requirements.yaml',
    'standard/review_questions.yaml',
    'docs/drainage-and-hydrology.md',
    'include/aowis/model/units/unit_profile.h',
)
REGISTRY = 'include/aowis/model/units/canonical_registry.h'
WIKI = 'standard/generated/wiki'
QUESTIONNAIRE = 'standard/generated/questionnaire.docx'

NEW_QUANTITY = '''
  - id: test_quantity
    unit: "mm/h"
    unit_name: "millimetre per hour (mm/h)"
    suffix: "mm_per_h"
    category: time
    definition: Test definition
    status: draft
    since: "0.2"
'''


def run(generator, root, *options):
    return subprocess.run([sys.executable, generator, root, *options],
                          text=True, capture_output=True, check=False)


def questionnaire_text(root):
    with zipfile.ZipFile(root / QUESTIONNAIRE) as archive:
        return archive.read('word/document.xml').decode('utf-8')


def expect(condition, message):
    if not condition:
        raise AssertionError(message)


def check_review_questions(root, generator, rejects):
    quantities = root / 'standard/quantities.yaml'
    questions = root / 'standard/review_questions.yaml'
    docs = root / 'docs/drainage-and-hydrology.md'

    def change(path, before, after):
        text = path.read_text(encoding='utf-8')
        expect(before in text, f'{path.name} does not contain "{before}"')
        path.write_text(text.replace(before, after, 1), encoding='utf-8')

    # The test data must not depend on which questions are still open.
    quantity = NEW_QUANTITY.replace(
        'definition: Test definition',
        'definition: Definition to check\n    ai_drafted: true\n'
        '    review_questions: [RQ-998, RQ-999]')
    question = '''
  - id: RQ-998
    title: Test title
    audience: engineers
    status: open
    quantities: [test_quantity]
    question: Question for engineers?
    provisional: Choice
    reason: Reason
    follow_up: Internal task
'''
    second = (question.replace('RQ-998', 'RQ-999')
              .replace('audience: engineers', 'audience: project')
              .replace('for engineers', 'for programmers'))
    change(quantities, '\nquantities:\n', '\nquantities:\n' + quantity)
    change(questions, '\nquestions:\n', '\nquestions:\n' + question + second)
    with docs.open('a', encoding='utf-8') as file:
        file.write('\n| `test_quantity` | RQ-998, RQ-999 |\n')
    result = run(generator, root)
    expect(result.returncode == 0, result.stderr)
    text = questionnaire_text(root)
    for part, listed in (('Question for engineers?', True), ('Definition to check', True),
                         ('Question for programmers?', False), ('Internal task', False),
                         ('test_quantity', False)):
        expect((part in text) == listed, f'questionnaire: wrong handling of "{part}"')

    answer = ('reviewers:\n  - {id: R1, role: Tester}\nanswers:\n  - {reviewer: R1, '
              'question: RQ-998, date: "2027-01-31", text: Fine}\n')
    data = questions.read_text(encoding='utf-8')
    data = data[:data.index('\nreviewers:') + 1] + answer
    questions.write_text(data, encoding='utf-8')
    result = run(generator, root)
    expect(result.returncode == 0, result.stderr)

    # Every broken pointer and incomplete entry is rejected.
    for path, before, after, message in (
            (quantities, '[RQ-998, RQ-999]', '[RQ-998]', 'RQ-999: names test_quantity'),
            (quantities, '[RQ-998, RQ-999]', '[RQ-998, RQ-999, RQ-997]',
             'test_quantity: names RQ-997'),
            (questions, 'quantities: [test_quantity]', 'quantities: [test_quantity, none]',
             'RQ-998: names none'),
            (docs, '| RQ-998, RQ-999 |', '| RQ-998 |', 'must name RQ-998, RQ-999'),
            (docs, '| RQ-998, RQ-999 |', '| RQ-998, RQ-999, RQ-997 |', 'must name RQ-998'),
            (questions, 'status: open', 'status: decided', 'RQ-998: a decision is needed'),
            (questions, 'audience: engineers', 'audience: all', 'RQ-998: audience must be'),
            (questions, 'role: Tester', 'role: Tester, name: A B', 'R1: a name needs'),
            (questions, 'reviewer: R1', 'reviewer: R2', 'unknown reviewer "R2"'),
            (questions, 'question: RQ-998', 'question: RQ-997', 'unknown question "RQ-997"'),
            (questions, '2027-01-31', '31.1.2027', 'date must be YYYY-MM-DD')):
        content = path.read_text(encoding='utf-8')
        change(path, before, after)
        rejects(message)
        path.write_text(content, encoding='utf-8')

    # A decided question leaves the questionnaire and the tables of the docs.
    change(questions, 'status: open', 'status: decided\n    decision: Done')
    rejects('must name RQ-999')
    change(docs, '| RQ-998, RQ-999 |', '| RQ-999 |')
    result = run(generator, root)
    expect(result.returncode == 0, result.stderr)
    expect('Question for engineers?' not in questionnaire_text(root),
           'questionnaire contains a decided question')


def main():
    source = Path(sys.argv[1]).resolve()
    generator = source / 'tools/generate_standard.py'

    result = run(generator, source, '--check')
    if result.returncode == EXIT_MISSING_YAML:
        print(result.stderr.strip())
        return EXIT_MISSING_YAML
    expect(result.returncode == 0, result.stderr)

    with tempfile.TemporaryDirectory(prefix='aowis-standard-test-') as temp:
        root = Path(temp)
        for name in SOURCES:
            (root / name).parent.mkdir(parents=True, exist_ok=True)
            shutil.copy(source / name, root / name)
        quantities = root / 'standard/quantities.yaml'
        requirements = root / 'standard/requirements.yaml'
        original = quantities.read_text(encoding='utf-8')
        original_requirements = requirements.read_text(encoding='utf-8')

        def rejects(message):
            outcome = run(generator, root)
            expect(outcome.returncode == 1 and message in outcome.stderr,
                   f'expected "{message}", got: {outcome.stdout}{outcome.stderr}')

        expect(run(generator, root, '--check').returncode == 1,
               '--check accepted missing files')
        expect(run(generator, root).returncode == 0, 'generation failed')
        expect(run(generator, root, '--check').returncode == 0,
               'generated files are not stable')

        # A draft reaches neither the wiki nor C++; publishing adds it to the wiki.
        table = root / WIKI / 'time.wiki'
        for status, listed in (('draft', False), ('published', True)):
            entry = NEW_QUANTITY.replace('status: draft', f'status: {status}')
            quantities.write_text(original + entry, encoding='utf-8')
            result = run(generator, root)
            expect(result.returncode == 0, result.stderr)
            expect(('test_quantity' in table.read_text(encoding='utf-8')) == listed,
                   f'wrong wiki table for status {status}')
            expect('test_quantity' not in (root / REGISTRY).read_text(encoding='utf-8'),
                   'C++ contains a quantity that unit_profile.h does not list')

        # Files that are no longer needed are found and removed.
        old = root / WIKI / 'old.wiki'
        old.write_text('old', encoding='utf-8')
        expect(run(generator, root, '--check').returncode == 1, 'old file not found')
        run(generator, root)
        expect(not old.exists(), 'old file not removed')

        # Every kind of invalid entry is rejected.
        for before, after, message in (
                ('status: draft', 'status: published\n    ai_drafted: true',
                 'remove ai_drafted before publishing'),
                ('id: test_quantity', 'id: length', 'duplicate id'),
                ('"mm/h"', '"mm/hour"', 'not a known UCUM unit'),
                ('"mm_per_h"', '"mm_h"', 'suffix must be "mm_per_h"'),
                ('category: time', 'category: other', 'unknown category'),
                ('    definition: Test definition\n', '', 'missing field "definition"'),
                ('Test definition', '""', 'field "definition" is empty'),
                ('since:', 'limit: 1\n    since:', 'unknown field "limit"'),
                ('since:', 'minimum: 2\n    maximum: 1\n    since:',
                 'the minimum must be below the maximum')):
            expect(before in NEW_QUANTITY, before)
            quantities.write_text(original + NEW_QUANTITY.replace(before, after),
                                  encoding='utf-8')
            rejects(message)
        quantities.write_text(original.replace('- id: velocity\n', '- id: speed\n'),
                              encoding='utf-8')
        rejects('velocity: used in')

        quantities.write_text(original, encoding='utf-8')
        requirements.write_text(
            original_requirements.replace('levels: [MUST]', 'levels: [MAY]', 1),
            encoding='utf-8')
        rejects('levels must be [MUST]')
        requirements.write_text(original_requirements, encoding='utf-8')

        check_review_questions(root, generator, rejects)
    print('The generated standard files are correct.')
    return 0


if __name__ == '__main__':
    sys.exit(main())
