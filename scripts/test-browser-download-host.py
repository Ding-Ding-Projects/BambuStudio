"""Exercise the built browser host using Chromium's length-prefixed protocol."""
import json
import struct
import subprocess
import sys

HOST = sys.argv[1]
ORIGIN = "chrome-extension://beapempohkjjpcjdfojdlngcbamofiok/"


def exchange(message, origin=ORIGIN):
    body = json.dumps(message).encode()
    result = subprocess.run([HOST, origin], input=struct.pack("<I", len(body)) + body,
                            capture_output=True, timeout=10)
    if result.returncode:
        assert not result.stdout
        return None
    assert struct.unpack("<I", result.stdout[:4])[0] == len(result.stdout) - 4
    return json.loads(result.stdout[4:])


hello = {"type": "hello", "protocol": 1}
assert exchange(hello)["app"] == "Bambu Studio MD3"
assert exchange(hello, "chrome-extension://unknown/") is None
capture = dict(type="capture", protocol=1, captureId="test", fileName="sample.3mf",
               url="https://example.invalid/sample.3mf")
for changes in [{"url": "file:///sample.3mf"}, {"fileName": "../sample.3mf"},
                {"url": "https://name@example.invalid/model"}, {"fileName": "sample.exe"},
                {"url": "https://example.invalid/model&name=other"}, {"protocol": 2}]:
    reply = exchange(dict(capture, **changes))
    assert reply["status"] == "declined" and reply["captureId"] == "test"
print("Passed origin, hello, framing and six declined handoffs")
