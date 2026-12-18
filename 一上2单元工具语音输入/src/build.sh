#!/usr/bin/env bash
# Offline cross-build from Linux x86_64 with GCC 14 and GNU Binutils 2.44.
# Only the two application executables are distributed. No external DLL files.
set -eu
cd "$(dirname "$0")"
bash compile.sh VoiceBar.c VoiceBar-Windows.exe -DWETYPE=0
bash compile.sh VoiceBar.c VoiceBar-WeType.exe  -DWETYPE=1
sha256sum VoiceBar-Windows.exe VoiceBar-WeType.exe
