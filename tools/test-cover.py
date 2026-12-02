#!/usr/bin/env python3
"""Check the native Cover Flow renderer using the Q2 firmware's JPEG ABI."""
import argparse
import base64
from pathlib import Path
import subprocess
import tempfile

# Original solid-red 32 x 48 image, generated with Pillow.
JPEG = (
    "/9j/4AAQSkZJRgABAQAAAQABAAD/2wBDAAMCAgMCAgMDAwMEAwMEBQgFBQQEBQoHBwYIDAoMDAsKCwsNDhIQDQ4RDgsLEBYQERMUFRUVDA8XGBYUGBIUFRT/"
    "2wBDAQMEBAUEBQkFBQkUDQsNFBQUFBQUFBQUFBQUFBQUFBQUFBQUFBQUFBQUFBQUFBQUFBQUFBQUFBQUFBQUFBQUFBQUFBT/wAARCAAwACADASIAAhEBAxEB/"
    "8QAFQABAQAAAAAAAAAAAAAAAAAAAAf/xAAUEAEAAAAAAAAAAAAAAAAAAAAA/8QAFgEBAQEAAAAAAAAAAAAAAAAAAAcJ/8QAFBEBAAAAAAAAAAAAAAAAAAAAAP/aAAwDAQACEQMRAD8AhgCHtKAAAAAAAAAAH//Z"
)

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("binary", type=Path)
    parser.add_argument("--sysroot", type=Path)
    args = parser.parse_args()
    command = ["qemu-mipsel", "-L", str(args.sysroot)] if args.sysroot else []
    command.append(str(args.binary.resolve()))
    with tempfile.TemporaryDirectory() as temp:
        directory = Path(temp)
        (directory / "test.a26").write_bytes(b"ROM")
        (directory / "test.jpg").write_bytes(base64.b64decode(JPEG))
        (directory / "corrupt.jpg").write_bytes(b"not a valid jpeg")
        subprocess.run(command + ["--cover-smoke", str(directory), "test.a26"],
                       check=True, timeout=30)
        cache = directory / ".cover-cache"
        assert any(cache.iterdir()), "No disk thumbnail generated"

if __name__ == "__main__":
    main()
