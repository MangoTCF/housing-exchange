#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")"
output=build/workshop/housing-exchange
plugins="$output/content/tesmioloader/plugins"
mkdir -p "$plugins"
cp build/resident_relocation.dll "$plugins/"
mkdir -p "$output/content/tesmioloader/plugins/editor"
cp assets/*.png "$output/content/tesmioloader/plugins/editor/"
cp LICENSE "$output/content/LICENSE.txt"
cp README.md README.ru.md "$output/content/"
cp workshop/* "$output/"
git archive --format=zip --prefix=housing-exchange/ -o "$output/content/source.zip" HEAD
printf 'Upload content from %s\n' "$output/content"
