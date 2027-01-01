"""A web server with a red picture for every address, that writes what it was
asked for into /tmp/asked."""

import http.server
import struct
import zlib


def png(r, g, b):
    def part(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    return (b"\x89PNG\r\n\x1a\n" + part(b"IHDR", struct.pack(">IIBBBBB", 1, 1, 8, 2, 0, 0, 0))
            + part(b"IDAT", zlib.compress(bytes([0, r, g, b]))) + part(b"IEND", b""))


open("/tmp/asked", "w").close()


class Server(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        with open("/tmp/asked", "a") as file:
            file.write(self.path + "\n")
        body = png(200, 200, 255) if "back" in self.path else png(255, 0, 0)
        self.send_response(200)
        self.send_header("Content-Type", "image/png")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def log_message(self, *args):
        pass


http.server.ThreadingHTTPServer(("127.0.0.1", 8791), Server).serve_forever()
