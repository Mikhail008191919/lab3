CXX ?= g++
GO ?= go
CPPCHECK ?= cppcheck
GCOVR ?= gcovr
CPPFLAGS += -Icpp $(EXTRA_CPPFLAGS)
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic
SOURCES := $(wildcard cpp/*.cpp)
COVERFLAGS := -O0 -g --coverage
TESTS := gtest boost catch
CATCH_LIBS ?= $(shell pkg-config --libs catch2-with-main 2>/dev/null)
GTEST_LIBS ?= -lgtest_main -lgtest -pthread
BENCH_LIBS ?= -lbenchmark -pthread
.PHONY: all test coverage bench lint go-test go-coverage go-bench clean sanitize
all: main
main: main.cpp $(SOURCES) $(wildcard cpp/*.h)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -O2 main.cpp $(SOURCES) -o $@
build/gtest/tests: tests/gtest.cpp tests/scenarios.h $(SOURCES) $(wildcard cpp/*.h)
	mkdir -p build/gtest
	cd build/gtest && $(CXX) -I../../cpp $(EXTRA_CPPFLAGS) $(CXXFLAGS) $(COVERFLAGS) ../../cpp/*.cpp ../../tests/gtest.cpp $(EXTRA_LDFLAGS) $(GTEST_LIBS) -o tests
build/boost/tests: tests/boost.cpp tests/scenarios.h $(SOURCES) $(wildcard cpp/*.h)
	mkdir -p build/boost
	cd build/boost && $(CXX) -I../../cpp $(EXTRA_CPPFLAGS) $(CXXFLAGS) $(COVERFLAGS) ../../cpp/*.cpp ../../tests/boost.cpp -pthread -o tests
build/catch/tests: tests/catch.cpp tests/scenarios.h $(SOURCES) $(wildcard cpp/*.h)
	mkdir -p build/catch
	cd build/catch && $(CXX) -I../../cpp $(EXTRA_CPPFLAGS) $(CXXFLAGS) $(COVERFLAGS) ../../cpp/*.cpp ../../tests/catch.cpp $(EXTRA_LDFLAGS) $(CATCH_LIBS) -pthread -o tests
test: $(addprefix build/,$(addsuffix /tests,$(TESTS)))
	@set -e; for suite in $(TESTS); do (cd build/$$suite && rm -f *.gcda && ./tests); done
coverage: test
	@set -e; for suite in $(TESTS); do mkdir -p coverage/$$suite; $(GCOVR) -r . --filter 'cpp/' --object-directory build/$$suite --exclude-directories 'build/(?!'$$suite')' --html-details coverage/$$suite/index.html --json-summary coverage/$$suite/summary.json --print-summary --fail-under-line 85; $(GCOVR) -r . --filter 'cpp/' --object-directory build/$$suite --exclude-directories 'build/(?!'$$suite')' --exclude-throw-branches --exclude-unreachable-branches --json-summary coverage/$$suite/summary_filtered.json --html-details coverage/$$suite/filtered.html --print-summary --fail-under-branch 85; done
build/bench: benchmarks/bench.cpp $(SOURCES)
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -O2 $^ $(EXTRA_LDFLAGS) $(BENCH_LIBS) -o $@
BENCH_ARGS ?= --benchmark_min_time=0.02
bench: build/bench
	./build/bench $(BENCH_ARGS)
lint:
	$(CPPCHECK) --enable=warning,performance,portability --error-exitcode=1 --std=c++17 --suppress=missingIncludeSystem --suppress=normalCheckLevelMaxBranches -Icpp cpp main.cpp
	cd go && $(GO) vet ./...
	cd go && test -z "$$($(GO) fmt ./...)"
go-test:
	cd go && $(GO) test ./... -count=1
go-coverage:
	mkdir -p coverage/go
	cd go && $(GO) test ./ds -count=1 -coverprofile=../coverage/go/cover.out
	cd go && $(GO) tool cover -html=../coverage/go/cover.out -o ../coverage/go/index.html
	cd go && $(GO) tool cover -func=../coverage/go/cover.out
	cd go && $(GO) tool cover -func=../coverage/go/cover.out | awk '/total:/ {gsub(/%/, "", $$3); if ($$3 < 85) exit 1}'
go-bench:
	cd go && $(GO) test ./ds -run '^$$' -bench . -benchtime=50ms -benchmem
sanitize:
	mkdir -p build/sanitize
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -g -fsanitize=address,undefined $(SOURCES) tests/smoke.cpp -o build/sanitize/tests
	cd build/sanitize && ./tests
clean:
	rm -rf main build coverage
.PHONY: cross-test
build/interop_cpp: tests/interop.cpp $(SOURCES) $(wildcard cpp/*.h)
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -O2 tests/interop.cpp $(SOURCES) -o $@
cross-test: build/interop_cpp
	cd go && $(GO) build -buildvcs=false -o ../build/interop_go ./cmd/interop
	python3 tests/cross_language.py

.PHONY: cli-test
cli-test: main
	python3 tests/cli.py
