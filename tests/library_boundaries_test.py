#!/usr/bin/env python3
"""Every file belongs to exactly one MODEL library and includes only its own
library and the libraries below it. The libraries share one include directory,
so the compiler alone would not notice a wrong direction.

Usage: library_boundaries_test.py SOURCE_DIR
"""
import pathlib
import re
import sys

PUBLIC = 'include/aowis/model/'
# library: (libraries it may include, its files)
LIBRARIES = {
    'core': ((), (
        'src/core/*',
        PUBLIC + 'entity.h', PUBLIC + 'gis.h', PUBLIC + 'project.h',
        PUBLIC + 'revision.h', PUBLIC + 'uuid.h', PUBLIC + 'value_kind.h',
        PUBLIC + 'map/*.h', PUBLIC + 'units/*.h', PUBLIC + 'edit/model_edit_*.h',
        PUBLIC + 'serialization/*_core.h')),
    'distribution': (('core',), (
        'src/distribution/*',
        PUBLIC + 'hydraulic/*.h', PUBLIC + 'measurement/*.h',
        PUBLIC + 'edit/hydraulic_distribution_*.h',
        PUBLIC + 'serialization/*_distribution.h')),
    'drainage': (('core',), (
        'src/drainage/*',
        PUBLIC + 'drainage/*.h', PUBLIC + 'edit/hydraulic_drainage_*.h',
        PUBLIC + 'serialization/*_drainage.h')),
    'hydrology': (('core',), (
        'src/hydrology/*',
        PUBLIC + 'hydrology/*.h', PUBLIC + 'edit/hydrology_*.h',
        PUBLIC + 'serialization/*_hydrology.h')),
    'simulation': (('core',), (
        'src/simulation/*',
        PUBLIC + 'simulation/*.h', PUBLIC + 'serialization/*_simulation.h')),
    'model': (('core', 'distribution', 'drainage', 'hydrology', 'simulation'), (
        'src/*.cpp',
        PUBLIC + 'serialization/model_codec.h',
        PUBLIC + 'serialization/model_field_merge.h',
        PUBLIC + 'serialization/model_validation.h')),
}


def check(source):
    owner = {}
    problems = []
    for library, (_, patterns) in LIBRARIES.items():
        for pattern in patterns:
            for path in source.glob(pattern):
                if path in owner:
                    problems.append(f'{path.relative_to(source)} belongs to {owner[path]} and {library}')
                owner[path] = library
    files = [path for folder in ('src', 'include') for path in sorted((source / folder).rglob('*'))
             if path.suffix in ('.h', '.cpp')]
    for path in files:
        name = path.relative_to(source)
        if path not in owner:
            problems.append(f'{name} belongs to no library')
            continue
        library = owner[path]
        text = path.read_text(encoding='utf-8')
        for kind, included in re.findall(r'^\s*#\s*include\s*([<"])([^>"]+)[>"]', text, flags=re.M):
            if kind == '<' and not included.startswith('aowis/'):
                continue
            if included.endswith('.inc'):
                table = included.removesuffix('_enum_values.inc')
                if table != library and table not in LIBRARIES[library][0]:
                    problems.append(f'{name} ({library}) includes {included}')
                continue
            target = (source / 'include' / included if kind == '<' else path.parent / included).resolve()
            if target not in owner:
                problems.append(f'{name} includes unknown {included}')
            elif owner[target] != library and owner[target] not in LIBRARIES[library][0]:
                problems.append(f'{name} ({library}) includes {included} ({owner[target]})')
    return len(files), problems


def main():
    count, problems = check(pathlib.Path(sys.argv[1]).resolve())
    for problem in problems:
        print(problem, file=sys.stderr)
    if problems:
        return 1
    print(f'MODEL library boundaries: {count} files passed')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
