#!/bin/sh
# Prepare a list of dynamic library dependencies from a CMake install.
# Requires Linux ldd. Pass the staged installation prefix as $1.
# $Id$
# Andreas.Lange@Rhein-Main.de

if [ "$#" -ne 1 ] || [ ! -d "$1/bin" ]; then
    echo "Usage: $0 INSTALL_PREFIX" >&2
    exit 1
fi

find "$1" -type f -perm -111 -exec ldd {} + 2>/dev/null |
    awk '$2 == "=>" && $3 ~ /^\// { print $3 }' |
    sort -u
