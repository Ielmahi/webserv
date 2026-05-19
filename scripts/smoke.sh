#!/usr/bin/env bash
# Smoke tests for webserv. Usage:
#   ./scripts/smoke.sh                  # uses default config + port 8089
#   ./scripts/smoke.sh ./configs/x.conf 8089

set -u
CONF="${1:-configs/default.conf}"
PORT="${2:-8089}"
HOST="127.0.0.1:${PORT}"

# Start server (kill any stale one first)
pkill -f "./webserv configs" 2>/dev/null
sleep 0.5
./webserv "$CONF" > /tmp/webserv.log 2>&1 &
SERVER_PID=$!
trap "kill $SERVER_PID 2>/dev/null" EXIT
sleep 1

if ! kill -0 $SERVER_PID 2>/dev/null; then
    echo "server failed to start. log:"
    cat /tmp/webserv.log
    exit 1
fi

pass=0; fail=0
check() {
    local name="$1" expected="$2" got="$3"
    if [ "$got" = "$expected" ]; then
        echo "  PASS  $name  (got $got)"
        pass=$((pass+1))
    else
        echo "  FAIL  $name  (expected $expected, got $got)"
        fail=$((fail+1))
    fi
}

# --- basic GET ---
code=$(curl -sS -o /dev/null -w "%{http_code}" --max-time 3 "http://${HOST}/")
check "GET /" "404" "$code"   # no "/" location in default.conf

# --- redirect ---
code=$(curl -sS -o /dev/null -w "%{http_code}" --max-time 3 "http://${HOST}/uploads")
check "GET /uploads -> redirect" "301" "$code"

# --- POST multipart (redirect takes precedence) ---
echo "hello $(date +%s)" > /tmp/smoke.txt
code=$(curl -sS -o /dev/null -w "%{http_code}" --max-time 5 \
        -F "file=@/tmp/smoke.txt" "http://${HOST}/uploads")
check "POST /uploads (redirect)" "301" "$code"

# --- malformed request line ---
got=$(printf 'BADREQ\r\n\r\n' | timeout 2 nc 127.0.0.1 "$PORT" | head -1 | awk '{print $2}')
check "Malformed request" "400" "$got"

# --- unknown method ---
got=$(printf 'PUT / HTTP/1.1\r\nHost: x\r\n\r\n' | timeout 2 nc 127.0.0.1 "$PORT" | head -1 | awk '{print $2}')
check "Unknown method PUT" "501" "$got"

# --- wrong version ---
got=$(printf 'GET / HTTP/2.0\r\nHost: x\r\n\r\n' | timeout 2 nc 127.0.0.1 "$PORT" | head -1 | awk '{print $2}')
check "Bad HTTP version" "505" "$got"

# --- chunked body parses ---
got=$(printf 'POST /uploads HTTP/1.1\r\nHost: x\r\nTransfer-Encoding: chunked\r\n\r\n5\r\nhello\r\n0\r\n\r\n' \
       | timeout 2 nc 127.0.0.1 "$PORT" | head -1 | awk '{print $2}')
check "Chunked body accepted" "301" "$got"  # 301 because /uploads has return

echo ""
echo "  Result: ${pass} passed, ${fail} failed"
exit $fail
