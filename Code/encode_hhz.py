#!/usr/bin/env python3
# encode_hhz.py — rebuild a signed .hhz save from edited JSON
# Mirrors save_file_manager.gd: header + zlib(JSON) + HMAC-SHA256(payload)
import base64, struct, zlib, json, hmac, hashlib, sys

MAGIC   = bytes([0x48, 0x48, 0x5A, 0x01])   # "HHZ\x01"
VERSION = 1
KEY     = b"SaNtA-sNoWbAlL-jAcK-fRoSt-2026!"

def encode(data: dict) -> str:
    json_bytes = json.dumps(data, separators=(",", ":")).encode("utf-8")
    payload    = zlib.compress(json_bytes, 6)          # zlib stream (78 9c…), = Godot COMPRESSION_DEFLATE
    sig_hex    = hmac.new(KEY, payload, hashlib.sha256).hexdigest().encode("ascii")  # 64 ASCII hex bytes
    header     = MAGIC + bytes([VERSION]) + struct.pack("<I", len(payload))          # 4+1+4 = 9 bytes
    blob       = header + payload + sig_hex
    return base64.b64encode(blob).decode("ascii")

if __name__ == "__main__":
    data = json.load(open(sys.argv[1]))
    out  = encode(data)
    dest = sys.argv[2] if len(sys.argv) > 2 else "forged.hhz"
    open(dest, "w").write(out)
    print(f"wrote {dest} ({len(out)} base64 chars)")
