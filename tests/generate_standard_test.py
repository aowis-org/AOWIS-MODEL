#!/usr/bin/env python3
"""Check the committed output of tools/generate_standard.py and its validation."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

EXIT_MISSING_YAML = 77
SOURCES = (
    'standard/quantities.yaml',
    'standard/requirements.yaml',
    'include/aowis/model/units/unit_profile.h',
)
REGISTRY = 'include/aowis/model/units/canonical_registry.h'
WIKI = 'standard/generated/wiki'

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


def expect(condition, message):
    if not condition:
        raise AssertionError(message)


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
    print('The generated standard files are correct.')
    return 0


if __name__ == '__main__':
    sys.exit(main())
