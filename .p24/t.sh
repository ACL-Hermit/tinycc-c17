T=../tcc
run(){ printf '%-28s ' "$1"; if $T -std=c17 -c "$1" -o /dev/null 2>e.txt; then echo OK; else echo "ERR $(head -1 e.txt)"; fi; }
for f in *.c; do run "$f"; done
