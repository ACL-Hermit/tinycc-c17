T=../tcc
run(){ n=$1; if $T -std=c17 -c $n -o /dev/null 2>t.txt; then r=TCC_OK; else r=TCC_ERR; fi; if gcc -std=c17 -w -c $n -o /dev/null 2>g.txt; then g=GCC_OK; else g=GCC_ERR; fi; s=""; [ "$r" != "$g" ] && s="   <<< DIFF"; printf '%-10s %-8s %-8s%s\n' "$n" "$r" "$g" "$s"; }
for f in c*.c; do run $f; done
