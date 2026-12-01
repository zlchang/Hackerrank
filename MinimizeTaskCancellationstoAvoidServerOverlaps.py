#!/bin/python3

import math
import os
import random
import re
import sys



#
# Complete the 'minTasksToCancelForNoConflict' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER n
#  2. INTEGER_ARRAY start_times
#  3. INTEGER_ARRAY end_times
#  4. 2D_INTEGER_ARRAY servers
#

def minTasksToCancelForNoConflict(n, start_times, end_times, servers):
    # Write your code here
    end_sorted = sorted(range(n), key=lambda x: end_times[x])
    last_end = {}
    counter = 0
    for i in end_sorted:
        s = start_times[i]
        e = end_times[i]
        flag = True;
        for srv in servers[i]:
            if srv in last_end and last_end[srv] > s:
                flag = False;
                break;
        if flag:
            counter += 1
            for srv in servers[i]:
                last_end[srv] = e
    return n - counter
        
   

if __name__ == '__main__':
    n = int(input().strip())

    start_times_count = int(input().strip())

    start_times = []

    for _ in range(start_times_count):
        start_times_item = int(input().strip())
        start_times.append(start_times_item)

    end_times_count = int(input().strip())

    end_times = []

    for _ in range(end_times_count):
        end_times_item = int(input().strip())
        end_times.append(end_times_item)

    servers_rows = int(input().strip())
    servers_columns = int(input().strip())

    servers = []

    for _ in range(servers_rows):
        servers.append(list(map(int, input().rstrip().split())))

    result = minTasksToCancelForNoConflict(n, start_times, end_times, servers)

    print(result)
