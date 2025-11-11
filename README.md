# The C Programming Language — Exercises (K&R, 2nd Edition)

This repository collects my solutions to exercises from *The C Programming Language* by Brian W. Kernighan and Dennis M. Ritchie.

Each exercise (or logical group of exercises) lives in its own directory, complete with:
- Implementation (`.c`, `.h`)
- Unit tests written with [CMocka](https://cmocka.org/)
- A `Makefile` for building and running tests
- Notes or commentary about design decisions

## 🧩 Repository Layout

c-programming-language/
├── README.md
├── .gitignore
├── .editorconfig
├── .gitattributes
├── .github/workflows/ci.yml
├── common/ # shared scripts or make fragments (optional)
│ ├── mk/
│ └── scripts/
├── ex01_20_detab_entab/ # Exercise 1.20–1.21 implementation + tests
│ ├── detab_.c/h
│ ├── entab_.c/h
│ ├── test_*cmocka.c
│ └── Makefile
└── ex01_xx.../ # Future exercises


## 🧰 Build & Run Locally

All exercises are self-contained. Inside each folder:

```bash
make          # builds executable(s) and tests
make test     # runs unit tests (including property tests)
```
## Dependencies

GCC or Clang with C17 support

CMocka for unit testing
(Ubuntu/Debian: sudo apt install libcmocka-dev)

## Run all exercises

From the repository root:
```bash
for d in ex*/; do (cd "$d" && make -j && make test); done
```
🧪 Continuous Integration

Each push or pull request triggers GitHub Actions to build and run all exercises on Ubuntu.
See .github/workflows/ci.yml

🤖 Use of AI and ChatGPT

This project was developed with the assistance of ChatGPT (GPT-5, OpenAI) as an interactive coding and learning partner.

I use AI tools primarily for:

Exploration and pedagogy – to discuss problem decomposition, algorithm design, and testing strategies.

Automation – to scaffold boilerplate such as Makefiles, CMocka tests, and CI workflows.

Reflection – to clarify concepts (e.g., idempotence, fuzz testing) and improve documentation.

All final code and documentation are reviewed, compiled, and tested manually.

The AI serves as a teaching collaborator, not an autonomous author. Each solution reflects an intentional learning process grounded in The C Programming Language by Kernighan and Ritchie, with modern tooling and testing practices layered on top.

> I view this project as an experiment in combining classical programming education with AI-assisted craftsmanship—using generative tools to accelerate understanding, not to replace it.
