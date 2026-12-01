#!/bin/python3

import math
import os
import random
import re
import sys



#
# Complete the 'allocateBandwidthMaxRevenue' function below.
#
# The function is expected to return a DOUBLE.
# The function accepts following parameters:
#  1. INTEGER N
#  2. INTEGER_ARRAY sizes
#  3. INTEGER_ARRAY revenues
#  4. LONG_INTEGER B
#

def allocateBandwidthMaxRevenue(N, sizes, revenues, B):
    # Write your code here
    rps = []
    for i in range(N):
        rps.append((revenues[i]/sizes[i], sizes[i]));
    rps.sort(reverse=True)
    res = 0.
    sumb = B
    for v in rps:
        if sumb > 0:
            if v[1] < sumb:
                res += v[0]*v[1]
                sumb -= v[1]
            else:
                res += sumb*v[0]
                sumb -= sumb
    return res;

if __name__ == '__main__':
    N = int(input().strip())

    sizes_count = int(input().strip())

    sizes = []

    for _ in range(sizes_count):
        sizes_item = int(input().strip())
        sizes.append(sizes_item)

    revenues_count = int(input().strip())

    revenues = []

    for _ in range(revenues_count):
        revenues_item = int(input().strip())
        revenues.append(revenues_item)

    B = int(input().strip())

    result = allocateBandwidthMaxRevenue(N, sizes, revenues, B)

    print(result)
