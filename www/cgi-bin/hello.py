#!/usr/bin/env python3
import sys, os
method = os.environ.get("REQUEST_METHOD", "")
body = ""
if method == "POST":
    try:
        length = int(os.environ.get("CONTENT_LENGTH", "0") or "0")
    except ValueError:
        length = 0
    body = sys.stdin.read(length)
sys.stdout.write("Content-Type: text/html\r\n\r\n")
sys.stdout.write("<html><body><h1>Python CGI OK</h1>")
sys.stdout.write("<p>method=%s</p>" % method)
sys.stdout.write("<p>query=%s</p>" % os.environ.get("QUERY_STRING", ""))
sys.stdout.write("<p>body=%s</p>" % body)
sys.stdout.write("</body></html>")
