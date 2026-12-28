# formulate constraints into series of linear equations and solve it
# let A be cordinate of A
# A at cord ==> A = (x, y)
# A is between cord B, C ==> 2A - B - C = (0, 0)
# A is (d1, d2) from D ==> A - D = (d1, d2)

import numpy as np
import sys
import re

lines = sys.stdin.read().splitlines()

# Assign each location a unique column index
names = sorted(set(re.findall(r"[A-Z]+", " ".join(lines))))
idx = {name: i for i, name in enumerate(names)}

m = len(lines)
n = len(names)

# AX = B
# A: coefficient matrix (m x n)
# X: coordinate matrix (n x 2)
# B: constant matrix (m x 2)
A = np.zeros((m, n))
B = np.zeros((m, 2))

for i, line in enumerate(lines):
    tokens = line.split()
    j = idx[tokens[0]]

    if tokens[2] == "at":
        # A = (x, y)
        A[i, j] = 1
        B[i] = list(map(int, tokens[3].split(",")))

    elif tokens[2] == "between":
        # 2A - B - C = (0, 0)
        A[i, j] = 2
        A[i, idx[tokens[3]]] -= 1
        A[i, idx[tokens[5]]] -= 1

    else:
        # A - D = (d1, d2)
        A[i, j] = 1
        A[i, idx[tokens[4]]] -= 1
        B[i] = list(map(int, tokens[2].split(",")))

# Solve the underdetermined system
X, _, rank, _ = np.linalg.lstsq(A, B, rcond=None)

# Verify that all constraints are satisfied
assert np.allclose(A @ X, B)

# Retrieve target coordinates
target = "X"
x, y = X[idx[target]]

print(f"{round(x)},{round(y)}")