#!/usr/bin/env python3
"""Bad network messages to a dedicated server (docs/MODERN.md, M-B35 to
M-B40). build/nettest.sh starts the server and this script.

  build/nettest.py <blood2|nm> [host] [port]

For each kind of message, the script connects as a client does (the
engine's own UDP protocol, src/engine/shared/tcpdriver.cpp and netmgr.cpp),
sends the message, disconnects, and then asks for the session name. A
server that does not answer has stopped: the exit status is 1, and the last
line names the message. Use it only with a server of your own.
"""
import random
import socket
import struct
import sys
import time

GUIDS = {
    "blood2": struct.pack("<IHH8B", 0x0C13E629, 0x419C, 0x11D2, 0x86, 0x0A, 0, 0x60, 0x97, 0x19, 0xA8, 0x42),
    "nm": struct.pack("<IHH8B", 0x0C13E628, 0x418C, 0x11D2, 0x86, 0x0A, 0, 0x60, 0x97, 0x18, 0xA9, 0x42),
}
QUERY, QUERYRESPONSE, CONNREQUEST, CONNACCEPTED = 1, 2, 3, 5
GUARANTEED = 0x80
HELLO, GOODBYE, UPDATE, SOUNDUPDATE, CONNECTSTAGE, COMMANDSTRING, MESSAGE = range(35, 42)
FILESTATUS, DATARECEIVED = 54, 56


def group(*parts):
    return b"\x01\x03" + b"".join(struct.pack("<H", len(p)) + p for p in parts)


def sure(data, number=0):
    """A guaranteed message: its number is after the data."""
    return bytes((data[0] | GUARANTEED,)) + data[1:] + struct.pack("<I", number)


B = lambda *v: bytes(v)
# (name, connect first?, datagrams)
CASES = [
    ("an empty datagram", False, [b""]),
    ("a driver message with no type", False, [b"\0"]),
    ("a query with a short GUID", False, [B(0, QUERY, 1, 2, 3)]),
    ("a connection request with a short GUID", False, [B(0, CONNREQUEST, 0, 1, 2)]),
    ("an unknown driver message", False, [B(0, 200) + b"x" * 40]),
    ("a datagram of 8000 bytes", False, [b"\x23" * 8000]),
    ("messages with only the id byte", True, [B(i) for i in range(35, 64)]),
    ("a guaranteed message with no number", True, [B(HELLO | GUARANTEED, 0)]),
    ("a guaranteed message with no id", True, [struct.pack("<I", GUARANTEED)]),
    ("a hello with a length of 65535", True, [B(HELLO, 255, 255, 1, 2)]),
    ("two hellos", True, [B(HELLO, 4, 0) + b"abcd", B(HELLO, 8, 0) + b"abcdefgh"]),
    ("a hello with one byte", True, [B(HELLO, 1)]),
    ("a connection stage with no data", True, [sure(B(CONNECTSTAGE))]),
    ("a connection stage of 255", True, [sure(B(CONNECTSTAGE, 255))]),
    ("a command string with no end", True, [B(COMMANDSTRING) + b"A" * 900]),
    ("an update with the command 255", True, [B(UPDATE, 10, 3, 255, 255, 255)]),
    ("an update that ends too soon", True, [B(UPDATE, 10, 255, 1, 2)]),
    ("an update with a sound of one byte", True, [B(UPDATE, 10, 0, 7)]),
    ("a sound update of an odd length", True, [B(SOUNDUPDATE, 1, 0, 2)]),
    ("a sound update with the object 65535", True, [B(SOUNDUPDATE) + b"\xff" * 64]),
    ("a game message with no data", True, [B(MESSAGE)]),
    ("game messages that end too soon", True, [B(MESSAGE, i) for i in range(256)]),
    ("a group with an empty message", True, [group(b"")]),
    ("a group with a wrong length", True, [b"\x01\x03\xff\xff\x01"]),
    ("a disconnect in a group, and messages after it", True, [group(b"\x01\x01", B(HELLO, 0, 0), B(UPDATE, 1, 0))]),
    ("a goodbye in a group, and messages after it", True, [group(B(GOODBYE), B(HELLO, 0, 0), B(UPDATE, 1, 0))]),
    ("a group in a group", True, [group(group(group(B(UPDATE, 1, 0))))]),
    ("a short acknowledgement", True, [b"\x01\x00\x01"]),
    ("an unknown internal message", True, [b"\x01\xc8" + b"z" * 20]),
    ("file blocks that nobody sent", True, [B(DATARECEIVED), B(DATARECEIVED) + b"q" * 30]),
    ("a file status for all files", True, [B(FILESTATUS) + b"".join(struct.pack("<H", 0x8000 | i) for i in range(400))]),
    ("a file status of an odd length", True, [B(FILESTATUS, 1, 0, 2)]),
]


def random_messages(seed, count):
    """Messages of the client's kinds with random data (the same for a seed)."""
    r = random.Random(seed)
    out = []
    for n in range(count):
        body = bytes(r.randrange(256) for _ in range(r.randrange(40)))
        d = B(r.choice((HELLO, UPDATE, SOUNDUPDATE, CONNECTSTAGE, COMMANDSTRING, MESSAGE, DATARECEIVED, FILESTATUS))) + body
        out.append(r.choice((d, d, group(d), b"\x01" + body)))
    return out


CASES += [("200 random messages (%d)" % i, True, random_messages(i, 200)) for i in range(10)]


def open_socket():
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    s.settimeout(0.5)
    return s


def ask(sock, addr, data, wanted, seconds):
    """Send data until a driver message of the type `wanted` comes back."""
    end = time.time() + seconds
    while time.time() < end:
        sock.sendto(data, addr)
        try:
            while True:
                answer = sock.recv(65535)
                if answer[:1] == b"\0" and answer[1:2] == bytes((wanted,)):
                    return answer
        except (socket.timeout, ConnectionRefusedError):
            time.sleep(0.05)
    return None


def session_name(addr, guid, seconds):
    sock = open_socket()
    answer = ask(sock, addr, B(0, QUERY) + guid + b"\x07", QUERYRESPONSE, seconds)
    sock.close()
    return answer


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in GUIDS:
        sys.exit(__doc__)
    guid = GUIDS[sys.argv[1]]
    addr = (sys.argv[2] if len(sys.argv) > 2 else "127.0.0.1", int(sys.argv[3]) if len(sys.argv) > 3 else 27888)

    answer = session_name(addr, guid, 90)
    if not answer:
        print("NO SERVER: no answer to the first query")
        return 2
    print("session:", answer[2:-1].split(b"\0")[0].decode("latin-1"), flush=True)

    for name, connect, datagrams in CASES:
        sock = open_socket()
        if connect and not ask(sock, addr, B(0, CONNREQUEST, 0) + guid, CONNACCEPTED, 5):
            print("FAILED: no connection before:", name)
            return 1
        for d in datagrams:
            try:
                sock.sendto(d, addr)
            except ConnectionRefusedError:
                pass
        time.sleep(0.3)
        sock.sendto(b"\x01\x01", addr)      # the engine's disconnect
        time.sleep(0.1)
        sock.close()
        if not session_name(addr, guid, 8):
            print("FAILED: the server does not answer after:", name)
            return 1
        print("ok:", name, flush=True)
    print("PASSED: %d kinds of bad messages" % len(CASES))
    return 0


if __name__ == "__main__":
    sys.exit(main())
