#!/usr/bin/env python3
import os
import sys
import subprocess

MAGIC = b'\xDE\xAD\xBE\xEF'

def is_encrypted(file_path):
    try:
        with open(file_path, 'rb') as f:
            return f.read(4) == MAGIC
    except:
        return False

def decrypt_file(file_path):
    if not is_encrypted(file_path):
        print(f"[!] File {file_path} not encrypted. Skipping.")
        return
    subprocess.run(['./decrypt', file_path])

def scan_file_for_moo(file_path):
    try:
        with open(file_path, 'r', errors='ignore') as f:
            content = f.read()
            if 'moo' in content:
                print(f"[+] 'moo' found in {file_path}")
    except:
        pass

def process_path(path):
    if os.path.isdir(path):
        for root, dirs, files in os.walk(path):
            for name in files:
                full_path = os.path.join(root, name)
                scan_file_for_moo(full_path)
                decrypt_file(full_path)
    else:
        scan_file_for_moo(path)
        decrypt_file(path)

if __name__ == '__main__':
    if len(sys.argv) < 2:
        print(f"Usage: {sys.argv[0]} <file_or_directory>")
        sys.exit(1)
    for p in sys.argv[1:]:
        process_path(p)
