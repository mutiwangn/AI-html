#!/usr/bin/env bash
# Build a tiny freestanding Win32 GUI from plain C, using the GNU x86_64
# compiler's Microsoft ABI and GNU Binutils' i386pep target. No SDK needed.
#   bash build.sh app.c test.exe [-DOPTION=1 ...]
# Entrypoint: void start(void). Only CRT-free Win32 calls. Fixed-width types:
# Win32 LONG, DWORD -> int, unsigned int. Use L"unicode" for wide strings.
set -eu
src="${1:?C source missing}"
out="${2:?EXE path missing}"
shift 2
tmp="$(mktemp -d)"
trap 'rm -f "$tmp"/*; rmdir "$tmp"' EXIT
cflags=(-std=c11 -m64 -mabi=ms -maccumulate-outgoing-args -ffreestanding -mno-red-zone -fshort-wchar -fno-asynchronous-unwind-tables -fno-unwind-tables -fno-ident -fno-merge-constants -fpie -c -Os -Wall -Wextra)
gcc "${cflags[@]}" "$@" "$src" -o "$tmp/main.o"
# Require position-independent code. Store pointers/callbacks at runtime,
# not in statically initialized arrays of pointers.
if objdump -r "$tmp/main.o" | grep 'R_X86_64_' | grep -vE 'R_X86_64_(PC32|PLT32)[[:space:]]'; then
    echo "Please avoid absolute relocations and nonlocal data." >&2
    exit 1
fi
declare -A api
for f in $(nm -u "$tmp/main.o" | awk '{print $NF}'); do
    case "$f" in
        CloseHandle|CreateMutexW|ExitProcess|GetCurrentProcessId|GetCurrentThreadId|GetLastError|GetModuleHandleW|GetTickCount|GetTickCount64|GlobalAlloc|GlobalFree|HeapAlloc|HeapFree|GetProcessHeap|SetLastError|Sleep|lstrlenW|MulDiv)
            dll=kernel32 ;;
        BitBlt|CreateCompatibleBitmap|CreateCompatibleDC|CreateFontW|CreateFontIndirectW|CreatePen|CreateRectRgn|CreateRoundRectRgn|CreateSolidBrush|DeleteDC|DeleteObject|Ellipse|GetDeviceCaps|GetStockObject|LineTo|MoveToEx|Polygon|Rectangle|RoundRect|SelectObject|SetBkMode|SetTextColor|SetBkColor|TextOutW|Arc|Pie|SetPixel|Polyline|SetDCPenColor|SetDCBrushColor|SetTextAlign)
            dll=gdi32 ;;
        BeginPaint|CreateWindowExW|DefWindowProcW|DestroyWindow|DispatchMessageW|DrawTextW|DrawIconEx|EndPaint|FillRect|FindWindowW|GetAncestor|GetAsyncKeyState|GetCapture|GetClientRect|GetCursorPos|GetDC|GetDesktopWindow|GetDpiForWindow|GetForegroundWindow|GetKeyState|GetMessageW|GetMonitorInfoW|GetSystemMetrics|GetWindowRect|InvalidateRect|IsWindow|IsWindowVisible|KillTimer|LoadCursorW|LoadIconW|MapVirtualKeyW|MessageBoxW|MonitorFromPoint|MonitorFromWindow|MoveWindow|PostMessageW|PostQuitMessage|RegisterClassExW|RegisterClassW|ReleaseCapture|ReleaseDC|ScreenToClient|SendInput|SetCapture|SetCursor|SetProcessDPIAware|SetTimer|SetWindowPos|SetWindowRgn|ShowWindow|SystemParametersInfoW|TranslateMessage|UnregisterClassW|UpdateWindow|WindowFromPoint|ClientToScreen|GetWindowThreadProcessId|RedrawWindow|IsIconic|IsZoomed|GetSysColorBrush|GetSysColor|TrackMouseEvent)
            dll=user32 ;;
        *) echo "Unmapped import: $f. Confirm its system library and add it in build.sh." >&2; exit 1 ;;
    esac
    api[$dll]="${api[$dll]-} $f"
done
libs=()
for dll in kernel32 user32 gdi32; do
    [ -n "${api[$dll]-}" ] || continue
    # Use ld --out-implib with .def exports and temporary no-op declarations.
    # Only the import library is linked into the program, never placeholder code.
    printf "LIBRARY %s.dll\nEXPORTS\n" "$dll" > "$tmp/$dll.def"
    for f in ${api[$dll]}; do
        echo "$f" >> "$tmp/$dll.def"
        echo "void $f(void) {}"
    done | gcc "${cflags[@]}" -x c - -o "$tmp/$dll.o"
    ld -mi386pep --no-insert-timestamp --dll --out-implib "$tmp/lib$dll.a" -o "$tmp/$dll.placeholder" "$tmp/$dll.def" "$tmp/$dll.o"
    libs+=("$tmp/lib$dll.a")
done
ld -mi386pep --no-insert-timestamp --dynamicbase --nxcompat --high-entropy-va --subsystem windows -e start -o "$out" "$tmp/main.o" "${libs[@]}"
file "$out"
objdump -p "$out" | grep -E 'DLL Name:|<none>|Subsystem[[:blank:]]'
