CXXFLAGS ?= -std=c++17 -O2
BUILD := workspace/tests
TESTS := test crossings unions diameter polygon clip manhattan circles overlap hulls directions arithmetic quadrilateral lattice triangles calipers minkowski distance kdtree
BINS := $(foreach mode,0 1,$(addprefix $(BUILD)/$(mode)/,$(TESTS)))

.PHONY: test size benchmark

test: size $(BINS)
	@set -e; for bin in $(BINS); do echo "Running $$bin"; "$$bin"; done

size:
	@bytes=$$(wc -c < solver.hpp); echo "solver.hpp: $$bytes / 262144 bytes"; test "$$bytes" -le 262144

benchmark: size $(BUILD)/1/benchmark
	$(BUILD)/1/benchmark

$(BUILD)/0/%: tests/%.cpp solver.hpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -I. -DGS_USE_CPP_INT=0 $< -o $@

$(BUILD)/1/%: tests/%.cpp solver.hpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -I. -DGS_USE_CPP_INT=1 $< -o $@
