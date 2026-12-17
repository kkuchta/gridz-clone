# Serves the repository for the browser game so every push reaches the page.
#
# A plain static server sends Last-Modified but no Cache-Control, so a browser reuses a file
# it has without asking, for up to a tenth of the file's age: after a push the page can run
# yesterday's main.js beside today's assets.js. This server sends Cache-Control: no-cache, so
# the browser asks each time (a 304 when nothing changed), and serves /game/ with
# <base href="/v/<commit>/game/">: every script, art, sound and level URL the page builds is
# relative, so all of them carry the commit, and a file cached from an earlier commit is never
# used. /v/<anything>/ is stripped before the file is looked up.
#
# Usage: python3 game/tools/serve.py [port]    then open http://localhost:<port>/game/
import os, re, subprocess, sys
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer

ROOT = os.path.realpath(os.path.join(os.path.dirname(__file__), '..', '..'))
VERSIONED = re.compile(r'^/v/[^/]+(/.*)$')


def commit():
    try:
        return subprocess.run(['git', 'rev-parse', '--short', 'HEAD'], cwd=ROOT, capture_output=True, text=True, check=True).stdout.strip()
    except (OSError, subprocess.CalledProcessError):
        return 'dev'


class Handler(SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header('Cache-Control', 'no-cache')
        super().end_headers()

    def do_GET(self):
        path, _, query = self.path.partition('?')
        if path in ('/game/', '/game/index.html'):
            with open(os.path.join(ROOT, 'game', 'index.html'), 'rb') as f:
                html = f.read().replace(b'<head>', f'<head>\n<base href="/v/{commit()}/game/">'.encode(), 1)
            self.send_response(200)
            self.send_header('Content-Type', 'text/html; charset=utf-8')
            self.send_header('Content-Length', str(len(html)))
            self.end_headers()
            self.wfile.write(html)
            return
        self.unversion()
        super().do_GET()

    def do_HEAD(self):
        self.unversion()
        super().do_HEAD()

    def unversion(self):
        path, _, query = self.path.partition('?')
        m = VERSIONED.match(path)
        if m: self.path = m.group(1) + ('?' + query if query else '')



if __name__ == '__main__':
    port = int(sys.argv[1]) if len(sys.argv) > 1 else int(os.environ.get('PORT', 8000))
    ThreadingHTTPServer(('', port), partial(Handler, directory=ROOT)).serve_forever()
