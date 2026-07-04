## How to run this problem
Download from Online Judge

Include only these files in your build:
grader.cpp
hieroglyphs.cpp
hieroglyphs.h

Place test case copy paste into console of IDE will run

Running CMake will compile the judge and your solution together.

## Solution Summary 

The program finds a universal common subsequence (UCS) of two integer sequences by first removing values not present in both and coordinate‑compressing the rest, then constructing a candidate subsequence via greedy queue/occurrence logic and verifying it with two structural checks based on index vectors and RMQ to detect forbidden crossings; if the candidate passes both directional checks it’s mapped back to original values and returned, otherwise [-1] is output.
