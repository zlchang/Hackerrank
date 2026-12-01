#!/bin/python3

import math
import os
import random
import re
import sys



#
# Complete the 'findZeroSumTripletsInWindow' function below.
#
# The function is expected to return a 2D_INTEGER_ARRAY.
# The function accepts following parameters:
#  1. INTEGER_ARRAY readings
#  2. INTEGER windowSize
#

def findZeroSumTripletsInWindow(readings, windowSize):
    # Write your code here
    n = len(readings)
    if n < 3 or windowSize < 3: 
        return []
    triplets = {};
    for i in range(n-2):
        a = readings[i];
        right = min(i+windowSize, n);
        seen = set();
        for j in range(i+1, right):
            b = readings[j];
            c = - a - b
            if c in seen:
                t = tuple(sorted((a,b,c)))
                if t in triplets:
                    triplets[t] = min(triplets[t], j);
                else:
                    triplets[t] = j; 
            else:
                seen.add(b);

    ordered = set()
    for t in sorted(triplets, key=lambda x: (max(0, triplets[x]-windowSize+1), x)):
        ordered.add(t)
    return [list(t) for t in ordered]

if __name__ == '__main__':
    readings_count = int(input().strip())

    readings = []

    for _ in range(readings_count):
        readings_item = int(input().strip())
        readings.append(readings_item)

    windowSize = int(input().strip())

    result = findZeroSumTripletsInWindow(readings, windowSize)

    print('\n'.join([' '.join(map(str, x)) for x in result]))
