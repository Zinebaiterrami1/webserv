#!/usr/bin/env python3
import os
import sys

print("Content-Type: text/plain\n")

print("=== ENV ===")
print("METHOD:", os.environ.get("REQUEST_METHOD"))
print("CONTENT_LENGTH:", os.environ.get("CONTENT_LENGTH"))
print("CONTENT_TYPE:", os.environ.get("CONTENT_TYPE"))

length = int(os.environ.get("CONTENT_LENGTH", 0))
body = sys.stdin.read(length)

print("\n=== BODY ===")
print(body)