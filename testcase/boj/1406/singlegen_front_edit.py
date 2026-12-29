# Target bug class: O(N * M) shifting in contiguous containers (std::string, std::vector, std::deque)
# on repeated inserts near the front/middle instead of O(1) cursor edits (std::list or two stacks).
#
# Parameters (within statement bounds: N <= 100_000, M <= 500_000, length <= 600_000):
# - Phase 0: initial string of N = 100_000 'a' characters (cursor starts at end = 100_000).
# - Phase 1: 100_000 'L' commands move the cursor to index 0 (suffix length = 100_000).
# - Phase 2: 100_000 pairs of ('P b', 'L') keep the cursor at index 0 while growing the
#   suffix to 200_000 (~1.5e10 bytes shifted for vector/string).
# - Phase 3: 200_000 'P c' commands shift the 200_000-character suffix on every insert while
#   advancing the cursor from 0 to 200_000 (~4.0e10 bytes shifted for vector/string, and
#   ~2.0e10 bytes even for std::deque).
# Final string length is 400_000 <= 600_000.

import sys

N = 100_000
M = 500_000

out = sys.stdout.write
out("a" * N + "\n")
out(f"{M}\n")
out("L\n" * N)
out("P b\nL\n" * 100_000)
out("P c\n" * 200_000)
