# AOWIS measurement standard

This folder holds the requirements and quantity definitions of the AOWIS measurement
standard, so that the wiki and the code can both be updated from one place.

| File | Content |
|---|---|
| `requirements.yaml` | The numbered REQ-MEAS and REQ-MEAS-UI requirements. |
| `quantities.yaml` | Every measurement quantity with its one canonical unit. |
| `review_questions.yaml` | Open questions about the quantities, provisional choices, and the answers of reviewers. |
| `boundaries.md` | Draft: the areas of the model, their borders and links, and the rules they share. |
| `generated/` | Wiki pages, JSON files and the questionnaire for water engineers, made from the YAML files. |

`include/aowis/model/units/canonical_registry.h` is generated from `quantities.yaml`,
too. Never edit generated files by hand. See [LICENSE.md](LICENSE.md) for the licenses.

## Changing the standard

1. Edit the YAML files.
2. Run `./tools/generate_standard.py`. It needs PyYAML (`python3-yaml` on Debian and
   Ubuntu). It reports invalid entries and writes nothing until they are fixed.
3. Commit the YAML files together with the generated files. The test
   `aowis-model-standard` fails if they don't match.

Building the library doesn't need PyYAML. The test is skipped if PyYAML is missing.

### Publishing an entry

1. Check the unit, the meaning, the limits and the sign rule against a trusted source.
2. Write the definition in your own words.
3. Decide its open `review_questions`, if there are any. See [Review](#review-by-water-engineers).
4. Delete `ai_drafted`, and `missing_on_wiki` if it is there. Set `status: published`.
5. Fill in `usage` if the last column of the wiki table should not be empty.
6. Run the generator, and copy the changed file from `generated/wiki/` to the wiki.

Only published entries reach the wiki pages and the JSON files. The generator refuses
to publish an entry that is still marked `ai_drafted`.

### Review by water engineers

`review_questions.yaml` is the only place for open questions. Until a question is
decided, build on its provisional choice.

1. Send `generated/questionnaire.docx` to the reviewers. It contains the open questions
   with the audience `engineers`, and every definition marked `ai_drafted`.
2. Enter each reviewer under `reviewers`, by role. Add a name only with their permission.
3. Enter what they wrote under `answers`.
4. Once a question is decided, set `status: decided`, write the `decision`, and do what
   `follow_up` says. Remove the ID from the tables in
   [drainage-and-hydrology.md](../docs/drainage-and-hydrology.md). Keep the pointers in
   both YAML files, so that the reason for a choice can still be found.
5. Run the generator. Decided questions disappear from the questionnaire.

Never reuse an ID, and never change the meaning of a question that was already sent.
Add a new one instead.

A question and its quantities name each other. The generator and the test
`aowis-model-standard` fail if one side is missing, or if the tables in
drainage-and-hydrology.md don't name exactly the open questions of their quantities.

### Wiki pages

Each file in `generated/wiki/` holds one table or one block of requirements. Either
paste it over the existing one, or store it as a template, such as
`Template:Canonical Units/time`, and include that in the page. The second way needs
only one paste per change.

### Adding a quantity to the C++ model

`canonical_registry.h` contains the quantities that `unit_profile.h` lists, because
`conversion.h` requires both to match. To use a new quantity in C++, add it with its
display units to `unit_profile.h` and run the generator. Missing unit factors in
`conversion.h` are reported by the compiler. The status doesn't matter for C++.

## Requirements

| Field | Meaning |
|---|---|
| `id` | Requirement identifier. |
| `group` | One of the entries under `groups`, which match the requirement index on the wiki page Standard:Main Page. |
| `levels` | The normative keywords in the text, such as `MUST` or `MAY`. Empty if there is none. |
| `status` | `published` if it belongs on the wiki, `draft` if not yet. |
| `text` | The requirement itself. |

The group REQ-MEAS-UNI is in the wiki's index but has no numbered requirements yet.

## Quantities

| Field | Meaning |
|---|---|
| `id` | Quantity identifier. |
| `unit` | Canonical unit as a UCUM code. |
| `suffix` | Ending for field names. Empty for quantities with unit `1`. |
| `category` | One of the keys under `categories`. Each category is one table on the wiki. |
| `unit_name` | Written-out unit for the wiki table. Absent for unit `1`. |
| `definition` | What the quantity means. |
| `usage` | The wiki column "AOWIS Model / EPANET Mapping". |
| `source` | Reference for the entry. |
| `minimum`, `maximum` | Limits that hold for every use of the quantity. The limit itself is allowed. |
| `exclusive_minimum`, `exclusive_maximum` | The same, but the limit itself is not allowed. |
| `sign` | Which direction or case is positive. |
| `reference` | The point, level or datum the value is measured from. |
| `swmm` | Informative: where SWMM 5.2 uses the quantity, with SWMM's metric unit. |
| `status` | `published` if it belongs on the wiki, `draft` if not yet. |
| `since` | Version of the standard that introduces it. Provisional: the standard has no version numbers yet. |
| `ai_drafted` | `true` if an AI wrote the definition. Remove it once a person has reviewed and rewritten the entry (REQ-AI-001 to REQ-AI-008). |
| `missing_on_wiki` | `true` if the code has the quantity but the wiki does not. |
| `review_questions` | IDs of the questions about this quantity in `review_questions.yaml`. |

Only `id`, `unit`, `suffix`, `category`, `definition`, `status` and `since` are
required, and `unit_name` for every unit other than `1`.

For published quantities, `sign`, `reference`, `swmm` and the limits are not on the
wiki. They are AI-drafted proposals, not in any generated file, and partly based on
[model-value-rules.md](../docs/model-value-rules.md). A single field in the model may
have stricter limits than its quantity; those are listed there.

## Review questions

| Field | Meaning |
|---|---|
| `id` | `RQ-` and three digits. |
| `title`, `question`, `example` | The question in plain engineering language. The example is optional. |
| `audience` | `engineers` if it belongs in the questionnaire, `project` for software choices. |
| `status` | `open` or `decided`. |
| `quantities` | The quantities it affects. |
| `provisional`, `reason` | What we use until the question is decided, and why. |
| `follow_up` | What has to change in the standard or the model if the provisional choice is confirmed. |
| `decision` | The final choice. Only for decided questions. |

An entry under `reviewers` has an `id` and a `role`, and may have a `name` with
`name_permission: true`. An entry under `answers` has a `reviewer`, a `date`, a `text`,
and either a `question` or, for a comment on a definition, a `quantity`.

## What is not a quantity

Counts, priorities and other plain numbers are not quantities and do not belong here.
Coefficients whose unit depends on another parameter, such as the emitter coefficient
or the coefficients of a power-law storage curve, do not either (REQ-MEAS-009).
