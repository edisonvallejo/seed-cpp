SHELL := /bin/bash
.PHONY: help cpp-build cpp-check cpp-test tools-test report report-strict clean

BUILD_DIR ?= cpp/build
BUILD_TYPE ?= Debug
CLANG_TIDY ?= clang-tidy
REPORTS_DIR ?= reports
REPORT_FLAGS ?=
REPORT_CMD = python3 tools/generate_report.py \
	--cpp-junit "$(REPORTS_DIR)/cpp-junit.xml" $(REPORT_FLAGS)

help:
	@echo "Targets:"
	@echo "  cpp-build      Build C++ workspace"
	@echo "  cpp-check      Run clang-tidy (C++ Core Guidelines)"
	@echo "  cpp-test       Build & run C++ tests (writes JUnit XML)"
	@echo "  tools-test     Run Python tooling unit tests"
	@echo "  report         Generate reports/traceability.md & .json"
	@echo "  report-strict  Generate report & enforce CI gate"
	@echo "  clean          Remove build artifacts & generated reports"

cpp-build:
	cmake -S cpp -B "$(BUILD_DIR)" -DCMAKE_BUILD_TYPE=$(BUILD_TYPE) && \
	cmake --build "$(BUILD_DIR)" --parallel

cpp-check:
	@command -v "$(CLANG_TIDY)" >/dev/null || { echo "Error: $(CLANG_TIDY) not found (install clang-tidy or set CLANG_TIDY=...)."; exit 1; }
	cmake -S cpp -B "$(BUILD_DIR)" -DCMAKE_BUILD_TYPE=$(BUILD_TYPE) && \
	find cpp \( -path "$(BUILD_DIR)" -o -path "cpp/build" \) -prune -o -type f \( -name '*.cpp' -o -name '*.cc' -o -name '*.cxx' \) -exec "$(CLANG_TIDY)" -p "$(BUILD_DIR)" {} +

cpp-test: cpp-build
	@mkdir -p "$(REPORTS_DIR)"
	ctest --test-dir "$(BUILD_DIR)" --output-on-failure --output-junit "$(CURDIR)/$(REPORTS_DIR)/cpp-junit.xml"

tools-test:
	python3 -m unittest discover -s tools -v

report:
	$(REPORT_CMD)

report-strict:
	$(REPORT_CMD) --strict

clean:
	rm -rf "$(BUILD_DIR)" "$(REPORTS_DIR)"/*.{md,json,xml,txt}
