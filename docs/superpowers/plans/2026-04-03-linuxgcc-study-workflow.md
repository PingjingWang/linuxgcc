# Linux + C++ 学习仓库 Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build a small Linux + C++ learning repository with a CMake-based CLI tool, shell automation scripts, and Markdown docs that can be published as a static site.

**Architecture:** Start by creating the repo skeleton and the documentation site configuration, then implement the C++ CLI tool in small testable increments, and finally add shell scripts plus reusable learning docs. Keep each file focused on one responsibility: CMake builds the app, shell scripts automate common tasks, and Markdown documents capture the learning journey for static publishing.

**Tech Stack:** C++17, CMake, Bash, Markdown, MkDocs Material, Git

---

### Task 1: Create the repository skeleton and docs structure

**Files:**
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/CMakeLists.txt`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/mkdocs.yml`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/README.md`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/docs/index.md`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/docs/phase-1-environment.md`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/docs/phase-2-cpp-basics.md`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/docs/phase-3-shell-automation.md`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/docs/phase-4-review-and-publish.md`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/docs/roadmap.md`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/notes/.gitkeep`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/logs/.gitkeep`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/scripts/.gitkeep`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/app/studylog/.gitkeep`

- [ ] **Step 1: Write the failing test**

Create a simple repo-structure check script at `scripts/check-structure.sh` that expects the initial skeleton to exist:

```bash
#!/usr/bin/env bash
set -euo pipefail

for path in \
  CMakeLists.txt \
  mkdocs.yml \
  README.md \
  docs/index.md \
  docs/phase-1-environment.md \
  docs/phase-2-cpp-basics.md \
  docs/phase-3-shell-automation.md \
  docs/phase-4-review-and-publish.md \
  docs/roadmap.md \
  notes \
  logs \
  scripts \
  app/studylog
 do
  test -e "$path"
done
```

- [ ] **Step 2: Run test to verify it fails**

Run: `bash scripts/check-structure.sh`
Expected: FAIL because the repository is still empty.

- [ ] **Step 3: Write minimal implementation**

Create the directories and files above with lightweight starter content:

```markdown
# linuxgcc

A Linux + C++ learning repository with docs, scripts, and a small CLI tool.
```

```yaml
site_name: linuxgcc study log
nav:
  - Home: docs/index.md
  - Phase 1: docs/phase-1-environment.md
  - Phase 2: docs/phase-2-cpp-basics.md
  - Phase 3: docs/phase-3-shell-automation.md
  - Phase 4: docs/phase-4-review-and-publish.md
  - Roadmap: docs/roadmap.md
```

```cmake
cmake_minimum_required(VERSION 3.16)
project(linuxgcc_study_log LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_subdirectory(app/studylog)
```

```markdown
# Home

This repository documents a Linux + C++ learning workflow.
```

- [ ] **Step 4: Run test to verify it passes**

Run: `bash scripts/check-structure.sh`
Expected: PASS with no output.

- [ ] **Step 5: Commit**

```bash
git add CMakeLists.txt mkdocs.yml README.md docs scripts notes logs app/studylog
git commit -m "docs: add repository skeleton for study workflow"
```

### Task 2: Add the C++ CLI tool scaffold

**Files:**
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/app/studylog/CMakeLists.txt`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/app/studylog/main.cpp`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/app/studylog/studylog.h`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/app/studylog/studylog.cpp`
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/CMakeLists.txt`

- [ ] **Step 1: Write the failing test**

Add a build-and-run check script at `scripts/check-studylog-help.sh`:

```bash
#!/usr/bin/env bash
set -euo pipefail
cmake -S . -B build
cmake --build build
output=$(./build/app/studylog/studylog --help)
printf '%s\n' "$output" | grep -F "studylog --help"
printf '%s\n' "$output" | grep -F "studylog add"
printf '%s\n' "$output" | grep -F "studylog list"
printf '%s\n' "$output" | grep -F "studylog show"
printf '%s\n' "$output" | grep -F "studylog export"
```

- [ ] **Step 2: Run test to verify it fails**

Run: `bash scripts/check-studylog-help.sh`
Expected: FAIL because the binary does not exist yet.

- [ ] **Step 3: Write minimal implementation**

`app/studylog/main.cpp`:

```cpp
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--help") {
        std::cout << "studylog --help\n"
                  << "studylog add\n"
                  << "studylog list\n"
                  << "studylog show\n"
                  << "studylog export\n";
        return 0;
    }

    std::cout << "studylog\n";
    return 0;
}
```

`app/studylog/CMakeLists.txt`:

```cmake
add_executable(studylog main.cpp studylog.cpp)
```

- [ ] **Step 4: Run test to verify it passes**

Run: `bash scripts/check-studylog-help.sh`
Expected: PASS and prints each command line.

- [ ] **Step 5: Commit**

```bash
git add app/studylog CMakeLists.txt scripts/check-studylog-help.sh
git commit -m "feat: add studylog cli help scaffold"
```

### Task 3: Implement note storage and listing

**Files:**
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/app/studylog/main.cpp`
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/app/studylog/studylog.h`
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/app/studylog/studylog.cpp`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/app/studylog/notes_store.txt` (test fixture used by the shell checks)
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/scripts/check-studylog-add-list.sh`

- [ ] **Step 1: Write the failing test**

Use a shell check that exercises add/list behavior against a temporary notes file:

```bash
#!/usr/bin/env bash
set -euo pipefail
cmake -S . -B build
cmake --build build
notes_file=$(mktemp)
trap 'rm -f "$notes_file"' EXIT
./build/app/studylog/studylog add --file "$notes_file" --title "Shell basics" --body "pwd, ls, cd"
output=$(./build/app/studylog/studylog list --file "$notes_file")
printf '%s\n' "$output" | grep -F "Shell basics"
printf '%s\n' "$output" | grep -F "pwd, ls, cd"
```

- [ ] **Step 2: Run test to verify it fails**

Run: `bash scripts/check-studylog-add-list.sh`
Expected: FAIL because `add` and `list` are not implemented yet.

- [ ] **Step 3: Write minimal implementation**

Implement a tiny file-backed format in `studylog.cpp` using plain text lines:

```cpp
#include "studylog.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace studylog {

void add_entry(const std::string& file, const std::string& title, const std::string& body) {
    std::ofstream out(file, std::ios::app);
    out << title << "|" << body << '\n';
}

void list_entries(const std::string& file) {
    std::ifstream in(file);
    std::string line;
    while (std::getline(in, line)) {
        std::cout << line << '\n';
    }
}

}  // namespace studylog
```

- [ ] **Step 4: Run test to verify it passes**

Run: `bash scripts/check-studylog-add-list.sh`
Expected: PASS and prints the stored entry.

- [ ] **Step 5: Commit**

```bash
git add app/studylog scripts/check-studylog-add-list.sh
git commit -m "feat: persist and list studylog notes"
```

### Task 4: Add export and search behavior

**Files:**
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/app/studylog/main.cpp`
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/app/studylog/studylog.h`
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/app/studylog/studylog.cpp`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/scripts/check-studylog-export-search.sh`

- [ ] **Step 1: Write the failing test**

```bash
#!/usr/bin/env bash
set -euo pipefail
cmake -S . -B build
cmake --build build
notes_file=$(mktemp)
export_file=$(mktemp)
trap 'rm -f "$notes_file" "$export_file"' EXIT
./build/app/studylog/studylog add --file "$notes_file" --title "CMake" --body "cmake -S . -B build"
./build/app/studylog/studylog export --file "$notes_file" --out "$export_file"
grep -F "# CMake" "$export_file"
grep -F "cmake -S . -B build" "$export_file"
```

- [ ] **Step 2: Run test to verify it fails**

Run: `bash scripts/check-studylog-export-search.sh`
Expected: FAIL because `export` is not implemented yet.

- [ ] **Step 3: Write minimal implementation**

```cpp
void export_markdown(const std::string& file, const std::string& out);
```

Implement it by copying entries into a Markdown file with a simple heading per note.

- [ ] **Step 4: Run test to verify it passes**

Run: `bash scripts/check-studylog-export-search.sh`
Expected: PASS and the exported file contains Markdown headings and body text.

- [ ] **Step 5: Commit**

```bash
git add app/studylog scripts/check-studylog-export-search.sh
git commit -m "feat: export studylog notes to markdown"
```

### Task 5: Add shell automation scripts

**Files:**
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/scripts/build.sh`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/scripts/run.sh`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/scripts/init-env.sh`
- Create: `/home/user_openclaude/Claude_Project/linuxgcc/scripts/export-notes.sh`
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/README.md`

- [ ] **Step 1: Write the failing test**

Create a script check that the automation scripts exist and are executable:

```bash
#!/usr/bin/env bash
set -euo pipefail
for script in scripts/build.sh scripts/run.sh scripts/init-env.sh scripts/export-notes.sh; do
  test -x "$script"
done
```

- [ ] **Step 2: Run test to verify it fails**

Run: `bash scripts/check-scripts-executable.sh`
Expected: FAIL because the scripts do not exist yet.

- [ ] **Step 3: Write minimal implementation**

```bash
#!/usr/bin/env bash
set -euo pipefail
cmake -S . -B build
cmake --build build
```

Apply the same pattern for `run.sh`, `init-env.sh`, and `export-notes.sh`, each with a single responsibility.

- [ ] **Step 4: Run test to verify it passes**

Run: `bash scripts/check-scripts-executable.sh`
Expected: PASS.

- [ ] **Step 5: Commit**

```bash
git add scripts README.md
git commit -m "feat: add shell automation scripts"
```

### Task 6: Add the documentation publishing workflow

**Files:**
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/mkdocs.yml`
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/docs/index.md`
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/docs/phase-1-environment.md`
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/docs/phase-2-cpp-basics.md`
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/docs/phase-3-shell-automation.md`
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/docs/phase-4-review-and-publish.md`
- Modify: `/home/user_openclaude/Claude_Project/linuxgcc/docs/roadmap.md`

- [ ] **Step 1: Write the failing test**

Add a documentation check script that verifies the Mermaid sections and phase pages exist:

```bash
#!/usr/bin/env bash
set -euo pipefail
for page in \
  docs/index.md \
  docs/phase-1-environment.md \
  docs/phase-2-cpp-basics.md \
  docs/phase-3-shell-automation.md \
  docs/phase-4-review-and-publish.md \
  docs/roadmap.md
 do
  test -s "$page"
done
grep -F "flowchart TD" docs/phase-1-environment.md
grep -F "flowchart TB" docs/index.md
```

- [ ] **Step 2: Run test to verify it fails**

Run: `bash scripts/check-docs.sh`
Expected: FAIL because the docs are not yet populated.

- [ ] **Step 3: Write minimal implementation**

Populate the docs with concise stage summaries, a home page, and at least one Mermaid diagram in the index page plus the workflow diagram in the environment page.

- [ ] **Step 4: Run test to verify it passes**

Run: `bash scripts/check-docs.sh`
Expected: PASS.

- [ ] **Step 5: Commit**

```bash
git add mkdocs.yml docs scripts/check-docs.sh
git commit -m "docs: add publishable learning documentation"
```

### Task 7: Final verification and release tagging

**Files:**
- Modify: all files touched above as needed for cleanup

- [ ] **Step 1: Write the failing test**

Run the full verification bundle:

```bash
bash scripts/check-structure.sh
bash scripts/check-studylog-help.sh
bash scripts/check-studylog-add-list.sh
bash scripts/check-studylog-export-search.sh
bash scripts/check-scripts-executable.sh
bash scripts/check-docs.sh
```

- [ ] **Step 2: Run test to verify it fails**

Expected: any failure indicates a missing or broken piece that must be fixed before completion.

- [ ] **Step 3: Write minimal implementation**

Make only the fixes required by the failing checks; keep the code and docs aligned with the learning goal.

- [ ] **Step 4: Run test to verify it passes**

Run the full verification bundle again.
Expected: all checks pass.

- [ ] **Step 5: Commit**

```bash
git add .
git commit -m "chore: finalize linuxgcc learning workflow"
```

## Self-Review

### 1. Spec coverage
- Repository skeleton and docs structure: Task 1
- C++ CLI scaffold and basic help: Task 2
- Note storage, list, search, export: Tasks 3 and 4
- Shell automation: Task 5
- Static-site-ready documentation: Task 6
- Final verification and release readiness: Task 7

### 2. Placeholder scan
No TBD/TODO placeholders remain in task steps. Every code-changing task includes concrete snippets or exact shell checks.

### 3. Type consistency
The CLI tool is consistently named `studylog` across the plan, shell checks, and docs. File paths are exact and repeated consistently.

## Execution handoff

Plan complete and saved to `docs/superpowers/plans/2026-04-03-linuxgcc-study-workflow.md`. Two execution options:

1. **Subagent-Driven (recommended)** - I dispatch a fresh subagent per task, review between tasks, fast iteration
2. **Inline Execution** - Execute tasks in this session using executing-plans, batch execution with checkpoints

Which approach?