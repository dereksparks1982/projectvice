#!/bin/sh
set -eu
root="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
output="${1:-$HOME/Documents/ProjectVice/ProjectVice-local.tgz}"
if [ -e "$output" ]; then
 echo "Export already exists: $output" >&2
 exit 1
fi
mkdir -p "$(dirname -- "$output")"
list="$(mktemp "${TMPDIR:-/tmp}/projectvice-export-list.XXXXXX")"
archive="$(mktemp "${output}.tmp.XXXXXX")"
trap 'rm -f -- "$list" "$archive"' EXIT HUP INT TERM
git -C "$root" ls-files -co --exclude-standard -z > "$list"
tar -C "$root" --null -T "$list" -czf "$archive"
mv -n -- "$archive" "$output"
if [ -e "$archive" ]; then
 echo "Export already exists: $output" >&2
 exit 1
fi
echo "Exported $output"
