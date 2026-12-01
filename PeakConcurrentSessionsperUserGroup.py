#!/bin/python3

import math
import os
import random
import re
import sys



#
# Complete the 'computeGroupPeakConcurrency' function below.
#
# The function is expected to return a 2D_INTEGER_ARRAY.
# The function accepts 2D_STRING_ARRAY events as parameter.
#

def computeGroupPeakConcurrency(events):
    # Write your code here
    #n = len(events)
    #order = sorted(range(n), key=lambda i: (int(events[i][0]), events[i][3]))
    events.sort(key=lambda x: (int(x[0]), x[3]))
    cntr = {}
    mcntr = {}
    for e in events:
        gid = int(e[2])
        etype = e[3]
        if gid not in cntr:
            cntr[gid] = 0
            mcntr[gid] = 0
        if etype == 'login':
            cntr[gid] += 1
            mcntr[gid] = max(mcntr[gid], cntr[gid])
        else:
            cntr[gid] -= 1
    res = []
    for kk, mc in mcntr.items():
        res.append([kk, mc])
    res.sort(key=lambda x: x[0])
    return res;

if __name__ == '__main__':
    events_rows = int(input().strip())
    events_columns = int(input().strip())

    events = []

    for _ in range(events_rows):
        events.append(input().rstrip().split())

    result = computeGroupPeakConcurrency(events)

    print('\n'.join([' '.join(map(str, x)) for x in result]))
