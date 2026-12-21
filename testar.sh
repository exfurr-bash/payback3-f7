#!/bin/sh
# Compatibility entry point for existing Portuguese commands.
set -eu
exec sh "$(dirname -- "$0")/test.sh" "$@"
