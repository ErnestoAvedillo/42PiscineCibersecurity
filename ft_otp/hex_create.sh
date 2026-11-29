#!/bin/bash
#
# Script to create a hexadecimal file containing the shared secret for HOTP
# Usage: ./hex_create.sh <filename>
#
openssl rand -hex 64 | tr -d '\n' > "$1"
echo "" >> "$1"