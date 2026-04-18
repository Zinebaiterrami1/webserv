#!/usr/bin/env python3

import sys

body = sys.stdin.read()

print("Content-Type: text/html")
print()
print("<h1>Body reçu :</h1>")
print("<pre>" + body + "</pre>")