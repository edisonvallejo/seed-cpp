# seed-cpp

Minimal **C++20** GitHub template repository with a **Requirements -> Design -> TDD -> CI Traceability Report** workflow. Shared guidelines, skills, and traceability tooling sync from [edisonvallejo/seed](https://github.com/edisonvallejo/seed).

## Structure

```text
seed-cpp/
├── AGENTS.md           # Traceability tags, agent rules, workspace skills
├── Makefile            # Build, lint, test, and report targets
├── .agents/skills/     # Drafting & review skills (synced from seed)
├── .github/            # PR template & C++ CI workflow
├── docs/
│   ├── guidelines/     # Shared docs/design/coding + C++ Core Guidelines (cpp.md)
│   ├── templates/      # Blank REQ and DES templates
│   ├── requirements/   # Example: REQ-001..003
│   └── design/         # Example: DES-001
├── cpp/                # C++20 CMake + GoogleTest + clang-tidy workspace
├── tools/              # Traceability reporter + unit tests (synced from seed)
└── reports/            # Generated reports (gitignored)
```

## Prerequisites & Quickstart

Requires **CMake 3.21+**, a **C++20 compiler**, **clang-tidy**, and **Python 3.9+**.

```bash
make cpp-check       # Run clang-tidy (C++ Core Guidelines)
make cpp-test        # Build & run GoogleTest suite (writes reports/cpp-junit.xml)
make tools-test      # Run traceability tool unit tests
make report          # Generate reports/traceability.md & .json
make report-strict   # Same, exiting non-zero on missing links or failures
```

**Example:** Zero-allocation `RingBuffer` traced end-to-end: [REQ-001](docs/requirements/REQ-001.md)–[REQ-003](docs/requirements/REQ-003.md) -> [DES-001](docs/design/DES-001.md) -> [ring_buffer.hpp](cpp/include/seed/ring_buffer.hpp) -> [test_ring_buffer.cpp](cpp/tests/test_ring_buffer.cpp) -> `reports/traceability.md`.

See [AGENTS.md](AGENTS.md) for traceability conventions and skills, and `docs/guidelines/` ([docs](docs/guidelines/docs.md), [design](docs/guidelines/design.md), [coding](docs/guidelines/coding.md), [cpp](docs/guidelines/cpp.md)) for standards.
