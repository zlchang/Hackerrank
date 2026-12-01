#!/bin/python3

import math
import os
import random
import re
import sys



#
# Complete the 'findSmallestSubstringWindow' function below.
#
# The function is expected to return an INTEGER_ARRAY.
# The function accepts following parameters:
#  1. STRING_ARRAY patterns
#  2. STRING S
#

def findSmallestSubstringWindow(patterns, S):
    # Write your code here
    events = []
    start = 0
    for i in patterns:
        x = 0
        found = S.find(i,x)
        while found != -1:
            j = S.find(i,x)
            k = j+len(i)-1
            events.append([j,k,i])
            start += 1
            x = j+1
            found = S.find(i,x)
    events = sorted(events, key= lambda x: x[0])    
    queue = []
    placeholder = []
    count = 0
    result = [-1,-1]
    for i in events:
        start = i[0]
        end = i[1]
        value = i[2]
        
        if value not in queue:
            queue.append(value)
            placeholder.append([start,end])
            count += 1
        elif value in queue:
            if queue.count(value) < patterns.count(value):
                placeholder.append([start,end])
                queue.append(value)
                count += 1
            else:
                index = queue.index(value)
                placeholder.pop(index)
                placeholder.append([start,end])
                queue.remove(value)
                queue.append(value)
        if count == len(patterns):
            if result[1]-result[0] > placeholder[-1][1]-placeholder[0][0] or result == [-1,-1]:
                result = [placeholder[0][0],placeholder[-1][1]]
    return result

if __name__ == '__main__':
    patterns_count = int(input().strip())

    patterns = []

    for _ in range(patterns_count):
        patterns_item = input()
        patterns.append(patterns_item)

    S = input()

    result = findSmallestSubstringWindow(patterns, S)

    print('\n'.join(map(str, result)))
