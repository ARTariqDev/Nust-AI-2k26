"""
CS-117 Lab 06 - Local Web Training Site
=======================================

ONE file, no installation needed: it only uses Python's standard library.

HOW TO RUN (on the instructor PC)
  1. Open Command Prompt in the folder that has this file.
  2. Type:   python lab06_server.py
  3. If Windows Firewall asks, click "Allow" (Private networks).
  4. The window prints the address to give students, for example:
         http://192.168.1.25:8000
  5. Leave the window open during the lab. Press Ctrl + C to stop.

If students cannot reach your PC (blocked network), each student can run this
same file on their own PC and open   http://localhost:8000

ROUTES (all harmless, no real data)
  /                 Normal page, status 200 (uses CSS, JavaScript and an image)
  /search?q=laptop  URL with a query string
  /get-form         Harmless GET form
  /post-form        Harmless POST form
  /redirect         302 redirect to /welcome-back
  /old-page         301 permanent redirect to /
  /missing          404 Not Found
  /forbidden        403 Forbidden
  /server-error     500 Internal Server Error
  /no-style         Page whose stylesheet is missing (Scenario B)
  /broken-page      Page with a missing image and a missing script (Scenario C)
  /starter.html     The HTML starter file for the HTML task
  /static/lab-image.png   Image students may use in their own page
"""

import base64
import html
import secrets
import socket
import sys
from datetime import datetime
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import urlparse, parse_qs

PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 8000

IMAGE_PNG = base64.b64decode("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")
FAVICON_PNG = base64.b64decode("iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAIAAAD8GO2jAAAFD0lEQVR4XrVWS28bVRQ+5955+hU/kqaPpHm0KYQW6IIVLFjwWCEqsYAFP4AtvwCJH4BY8AdYIbFFQgIhxIoitaCWqgjaQCFq0jS2k3psz4w9M/ccdGdc26lsN5uenT333nPu+R7nYr3Vg2cZ4lkersPIEiACIgIfIx0C6zjGymECROhFKuglx9nEDDnHcG15zByDG3ghHfqMrH8rVjMqZOAKoWPL41SjW4SIYaSw21nZv2stwbVEbFQurdUqcjo62/XQD5OCa47XIYUAHCVlZiLdR30DYlBhwLv3RAV2YuNsYcOUOC0Bw2jzMBDg4JFHRLrd6YJ8zsk5DjFjw+v7YdzuUSFnP66IDaEhnxiI0OpGeQuLOStbb1vm9z/98vEnnwkhsk1xol58/tyXX3xqmaaBCFGi8iYu16zBd0jZNJEnKYVUHPcipUmXrhFC3Lh958GDh7ZjZzUR0Y3bycFha+n0om4RM0gJSaKJNK3wLJjBtaUU6dEptVOO6xY5laVieUHnByClTPKy+w1YZJvGVz9sff71LceaRY9epD66svnBmxvdIFFhh4hYJSTKgOhUVvILy8wEAKYt+nu3syaMhBbF1AniRM2SUNhP+jEhIDP5937rHT6Qbil3+Q00LGBiUsyECBcv52/uD5o8SNCLkg/f3njn1bNTwU3XJwnNFawgoujRroNolheFYbfv/Bz++SMaiygksG7a79cDUpyxdngDDKOk6YWPifBkpDjhxdUqIvrNkOO+CjxCyVFfKJ+jIGxuYbCXgaNI5UQPUUtplKDjR9v7Ha2XScEApoEXlsuWIZmUe3qzNv8K6YaD64B7I+Fr3wjDyYjFigCiIxgQ8ULZvXx+YTaL9g/DM/N5BGBKKI4yrZK0gRK3ulY4CvIRFkmJO43ur3/taw5OCWawTHHltfXJOM0GOUnownJ1/XRl3E+AWSCPuzgCmoagiUaKOAtkADREx1Cels1jVYFRPPBzmWiHQivmtI+YhtCZ0haZhj48aGyJfnMqyFqT1OLef5BCnwke7aWGZ7b8aGghRLx8wgWAb69uP7dSyf53bLvtR9KwZoGcBurTRwmAGVdOOGeUNbyUEGiZYq/pd4K43e0LgQwQJagUubXVQu2Iko+APDEQYafZ94LBDYj4VNU5U3MQ8b3X1+/XuwdeT0os5a1qySE1U8mTuc9wsmLVSkZ2A2ZwLN3ArLRL69VuGNumzOec75ifCvLkKLoSYIL9IYJjS9uUDNpfASBs/iPjFmizQ6WUi0HG5oGSsxL159GcoSkzYcSojK/Meib2O3URewN6EBnFYkbIYQIGLIB1amDxWT5ZnCa68SDmzY3VUqkopUxHA8RJcm51qVIuERE22/0Dr2cbYuVk4TjHAcBuw++EyULFzXSQjbCdvbqeyQO0eK5UnK+WdYKG14tiurnVyDtaQU/NQcx+mLx0ft4ZexohYuoxg+2oHxKktOUB1ls9IbDta69OH3cDHxgajlJqfD4Tc7Vkz8+544ahx31aHAIoovHnjH4XBWH/5q0/zq0uEZEQaJqmH4Qtr1OtzHU6/uaFNdM0nsgxbA4ASCn+/ncnTpKcYytFJxdrjj18oIDmODPfvXd/e+fhwSPPssyXX9hotbu7e3UhRLlUWFtZkkJONrjMABC7QXD1+q1aZc5rd99/9y3XsYd+qFvEACpRKFBfjQEF9vuRZZkIGEWRbVtiyhQahm4LsZCCiZ8w/P8B3YrbuCVcdN0AAAAASUVORK5CYII=")

# Server-side memory for the session demo: session id -> number of requests
SESSIONS = {}

STYLE_CSS = """
body { font-family: Segoe UI, Arial, sans-serif; background: #F2F6FB; color: #1F3550;
       margin: 0; }
header { background: #0B2545; color: #FBFCFE; padding: 22px 40px; }
header h1 { margin: 0; font-size: 28px; }
header p { margin: 6px 0 0; color: #BFD3EE; }
main { max-width: 900px; margin: 28px auto; background: #FFFFFF; padding: 28px 40px;
       border-radius: 12px; box-shadow: 0 2px 10px rgba(11,37,69,0.08); }
h2 { color: #2457A6; margin-top: 28px; }
a { color: #2457A6; font-weight: 600; }
code { background: #EEF3FB; padding: 2px 6px; border-radius: 4px; }
.box { background: #EEF3FB; border-left: 6px solid #2457A6; padding: 12px 18px;
       border-radius: 6px; margin: 14px 0; }
.warn { background: #FEF3C7; border-left: 6px solid #B45309; }
table { border-collapse: collapse; width: 100%; }
td, th { border-bottom: 1px solid #DCE8F7; padding: 8px 10px; text-align: left; }
input, button { font-size: 16px; padding: 8px 12px; }
button { background: #2457A6; color: white; border: 0; border-radius: 6px; cursor: pointer; }
#js-line { color: #1E7A46; font-weight: 600; }
"""

APP_JS = """
// app.js - a tiny script so students can find a JavaScript request
document.addEventListener('DOMContentLoaded', function () {
  var line = document.getElementById('js-line');
  if (line) {
    line.textContent = 'This line was written by JavaScript (app.js) at ' +
                       new Date().toLocaleTimeString();
  }
  var c = document.getElementById('cookie-line');
  if (c) {
    c.textContent = 'Cookies this page can read: ' + (document.cookie || '(none)');
  }
});
"""

STARTER_HTML = """<!DOCTYPE html>
<html>
<head>
    <title>CS-117 Web Lab</title>
</head>
<body>
    <h1>My First Web Page</h1>
    <p>This page is written using HTML.</p>
</body>
</html>
"""


def page(title, body, css="/static/style.css", extra_head=""):
    css_link = f'<link rel="stylesheet" href="{css}">' if css else ""
    return f"""<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>{title}</title>
{css_link}
{extra_head}
</head>
<body>
<header><h1>CS-117 Web Lab Training Site</h1><p>{title}</p></header>
<main>
{body}
<p style="margin-top:30px"><a href="/">&larr; Back to the home page</a></p>
</main>
</body>
</html>"""


def home_body(session_id, count):
    return f"""
<p>This small website runs on the instructor's computer. It needs no Internet.</p>
<img src="/static/lab-image.png" alt="A browser sending a request to a server and getting a response" width="480">
<p id="js-line">If you can read this sentence, JavaScript did not run.</p>

<h2>Your session</h2>
<div class="box">
Lab session ID: <code>{session_id}</code><br>
Requests the server has counted for this session: <b>{count}</b><br>
<span id="cookie-line"></span>
</div>
<p>Refresh the page and watch the number grow: the session cookie lets the server
recognise that your requests belong together.</p>

<h2>Test pages</h2>
<table>
<tr><th>Link</th><th>What it shows</th></tr>
<tr><td><a href="/search?q=laptop">/search?q=laptop</a></td><td>A URL with a query string</td></tr>
<tr><td><a href="/get-form">/get-form</a></td><td>A GET form</td></tr>
<tr><td><a href="/post-form">/post-form</a></td><td>A POST form</td></tr>
<tr><td><a href="/redirect">/redirect</a></td><td>A redirect (302)</td></tr>
<tr><td><a href="/missing">/missing</a></td><td>Page not found (404)</td></tr>
<tr><td><a href="/no-style">/no-style</a></td><td>A page that looks broken</td></tr>
<tr><td><a href="/broken-page">/broken-page</a></td><td>A page with a problem</td></tr>
<tr><td><a href="/server-error">/server-error</a></td><td>A server problem</td></tr>
<tr><td><a href="/starter.html">/starter.html</a></td><td>Starter file for the HTML task</td></tr>
</table>
"""


class LabHandler(BaseHTTPRequestHandler):
    server_version = "CS117-LabServer/1.0"

    # ---------- helpers ----------
    def send_page(self, status, text, content_type="text/html; charset=utf-8",
                  cookies=None, cache=False):
        data = text.encode("utf-8") if isinstance(text, str) else text
        self.send_response(status)
        self.send_header("Content-Type", content_type)
        self.send_header("Content-Length", str(len(data)))
        self.send_header("X-Lab-Note", "CS-117 training server - harmless test data only")
        self.send_header("Cache-Control", "public, max-age=300" if cache else "no-cache")
        for c in cookies or []:
            self.send_header("Set-Cookie", c)
        self.end_headers()
        self.wfile.write(data)

    def redirect(self, status, location):
        self.send_response(status)
        self.send_header("Location", location)
        self.send_header("Content-Length", "0")
        self.end_headers()

    def get_cookie(self, name):
        raw = self.headers.get("Cookie", "")
        for part in raw.split(";"):
            if "=" in part:
                k, v = part.strip().split("=", 1)
                if k == name:
                    return v
        return None

    def not_found(self):
        self.send_page(404, page("404 - Page not found", f"""
<div class="box warn"><b>404 Not Found.</b> The server answered, but there is no page at
<code>{html.escape(self.path)}</code>.</div>
<p>So the network and the server are working. Only this address is wrong.</p>"""))

    # ---------- GET ----------
    def do_GET(self):
        url = urlparse(self.path)
        path = url.path

        if path == "/" or path == "/index.html":
            sid = self.get_cookie("lab_session")
            cookies = []
            if not sid or sid not in SESSIONS:
                sid = secrets.token_hex(4)
                SESSIONS[sid] = 0
                cookies.append(f"lab_session={sid}; Path=/; HttpOnly; SameSite=Lax")
            SESSIONS[sid] += 1
            cookies.append("lab_theme=blue; Path=/; SameSite=Lax")
            self.send_page(200, page("Home page (status 200)", home_body(sid, SESSIONS[sid]),
                                     extra_head='<script src="/static/app.js"></script>'),
                           cookies=cookies)

        elif path == "/static/style.css":
            self.send_page(200, STYLE_CSS, "text/css; charset=utf-8", cache=True)
        elif path == "/static/app.js":
            self.send_page(200, APP_JS, "application/javascript; charset=utf-8", cache=True)
        elif path in ("/static/lab-image.png", "/lab-image.png"):
            self.send_page(200, IMAGE_PNG, "image/png", cache=True)
        elif path == "/favicon.ico":
            self.send_page(200, FAVICON_PNG, "image/png", cache=True)

        elif path == "/search":
            q = parse_qs(url.query).get("q", [""])[0]
            self.send_page(200, page("Search result (GET)", f"""
<p>You searched for: <b>{html.escape(q) or '(nothing)'}</b></p>
<div class="box">Look at the address bar. With <b>GET</b>, what you typed is in the URL,
after the <code>?</code> : this is the <b>query string</b>.</div>"""))

        elif path == "/get-form":
            self.send_page(200, page("GET form", """
<p>Type any harmless word (for example a fruit) and press Search.</p>
<form method="GET" action="/search">
  <input name="q" placeholder="e.g. mango"> <button type="submit">Search</button>
</form>
<p>Then check the address bar and the Network panel: which method was used?</p>"""))

        elif path == "/post-form":
            self.send_page(200, page("POST form", """
<p>Type a harmless nickname (not your password!) and press Send.</p>
<form method="POST" action="/submit">
  <input name="nickname" placeholder="e.g. Blue Tiger"> <button type="submit">Send</button>
</form>
<p>Then check the address bar and the Network panel: which method was used?</p>"""))

        elif path == "/submit":
            self.send_page(200, page("Submit page", """
<p>This page only answers POST requests. Please use the <a href="/post-form">POST form</a>.</p>"""))

        elif path == "/redirect":
            self.redirect(302, "/welcome-back")
        elif path == "/old-page":
            self.redirect(301, "/")
        elif path == "/welcome-back":
            self.send_page(200, page("Redirect worked", """
<div class="box">You asked for <code>/redirect</code>, but the server answered
<b>302 Found</b> and sent your browser here instead.</div>
<p>In the Network panel you can see <b>two</b> requests: first the 302, then this page (200).
Tip: tick <b>Preserve log</b> so the first request stays in the list.</p>"""))

        elif path == "/missing":
            self.not_found()

        elif path == "/forbidden":
            self.send_page(403, page("403 - Forbidden", """
<div class="box warn"><b>403 Forbidden.</b> The server understood the request but will not
allow access to this page.</div>"""))

        elif path == "/server-error":
            self.send_page(500, page("500 - Internal Server Error", """
<div class="box warn"><b>500 Internal Server Error.</b> The request reached the server,
but something went wrong inside the server.</div>
<p>This is a server-side problem. Your network is fine.</p>"""))

        elif path == "/no-style":
            self.send_page(200, page("Page without styling", """
<p>This page has content, but its stylesheet could not be loaded.</p>
<p>Open the Network panel and refresh. Which request failed, and what status did it get?</p>
<ul><li>The HTML loaded.</li><li>The text is all here.</li><li>So why does it look plain?</li></ul>""",
                                     css="/static/styel.css"))

        elif path == "/broken-page":
            self.send_page(200, page("Page with a problem", """
<p>Most of this page works. Something is missing below.</p>
<img src="/static/campus-photo.png" alt="Campus photo" width="480">
<p>Open the Network panel and refresh. Which requests failed?</p>""",
                                     extra_head='<script src="/static/menu.js"></script>'))

        elif path == "/starter.html":
            self.send_page(200, STARTER_HTML)

        else:
            self.not_found()

    # ---------- POST ----------
    def do_POST(self):
        path = urlparse(self.path).path
        length = int(self.headers.get("Content-Length", 0) or 0)
        body = self.rfile.read(length).decode("utf-8", "replace")
        if path == "/submit":
            value = parse_qs(body).get("nickname", [""])[0]
            self.send_page(200, page("POST received", f"""
<p>The server received the nickname: <b>{html.escape(value) or '(nothing)'}</b></p>
<div class="box">Look at the address bar: it shows only <code>/submit</code>. With <b>POST</b>
the data travels in the <b>request body</b>, not in the URL.</div>
<div class="box warn">POST is <b>not</b> automatically secure. Only <b>HTTPS</b> encrypts it.
This lab site uses plain HTTP, so never type real passwords here.</div>"""))
        else:
            self.not_found()

    def log_message(self, fmt, *args):
        sys.stdout.write("%s  %s  %s\n" % (datetime.now().strftime("%H:%M:%S"),
                                            self.client_address[0], fmt % args))


def my_ip():
    try:
        s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        s.connect(("10.255.255.255", 1))
        ip = s.getsockname()[0]
        s.close()
        return ip
    except OSError:
        return "127.0.0.1"


if __name__ == "__main__":
    server = ThreadingHTTPServer(("0.0.0.0", PORT), LabHandler)
    print("=" * 60)
    print(" CS-117 Lab 06 training site is running")
    print(f" Give students this address:  http://{my_ip()}:{PORT}")
    print(f" On this PC you can also use: http://localhost:{PORT}")
    print(" Press Ctrl + C to stop.")
    print("=" * 60)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nServer stopped.")