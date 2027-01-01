#!/bin/bash
# Build each library with AddressSanitizer and UBSan and run its test.
#   tests/run.sh            all of them
#   tests/run.sh vector rb  only these
T=$(dirname "$(readlink -f "$0")"); R=$(dirname "$T"); O=$(mktemp -d); trap 'rm -rf "$O"' EXIT; bad=0
B="$R/BinTree"; V="$R/HashMap/lib/BinTree"
declare -A S=(
 [vector]="-I$R/Vector/include $T/vector.c $R/Vector/src/vector.c $R/Vector/src/vector_iter.c"
 [stack]="-I$R/Stack/include $T/stack.c $R/Stack/src/stack.c"
 [queue]="-I$R/Queue/include $T/queue.c $R/Queue/src/queue.c"
 [hashmap]="-I$R/HashMap/include -I$V/include -I$V/lib/Stack/include $T/hashmap.c $R/HashMap/src/hashmap.c $V/src/bst.c $V/src/bst_iter.c $V/lib/Stack/src/stack.c"
 [hashtable]="-I$R/Hashtable/include $T/hashtable.c $R/Hashtable/src/hashtable.c"
 [hashtable2]="-I$R/Hashtable.2/include $T/hashtable.c $R/Hashtable.2/src/hashtable.c"
 [hash]="-I$R/Hash/include -I$R/List/include $T/hash.c $R/Hash/src/hashtbl.c $R/Hash/src/hashkey_iter.c $R/List/src/list.c $R/List/src/listiter.c"
 [list]="-I$R/List/include $T/list.c $R/List/src/list.c $R/List/src/listiter.c"
 [bintree]="-I$B/include -I$B/lib/Stack/include $T/tree.c $B/src/bst.c $B/src/bst_iter.c $B/lib/Stack/src/stack.c"
 [hashmap_tree]="-DVENDORED -I$V/include -I$V/lib/Stack/include $T/tree.c $V/src/bst.c $V/src/bst_iter.c $V/lib/Stack/src/stack.c"
 [rbtree]="-I$R/RBTree/include $T/rb.c $R/RBTree/src/rbtree.c"
 [string]="-I$R/String $T/str.c $R/String/cstring.c"
 [heap]="$T/heap.c $R/Heap/heap.c"
 [hash_list]="-I$R/Hash/lib/List/include $T/list.c $R/Hash/lib/List/src/list.c $R/Hash/lib/List/src/listiter.c"
 [bmp_queue]="-I$R/BMP/lib/Queue/include $T/queue.c $R/BMP/lib/Queue/src/queue.c"
)
names=${@:-vector stack queue list hashmap hashtable hashtable2 hash bintree hashmap_tree rbtree string heap hash_list bmp_queue}
for n in $names; do
  echo "== $n"
  if ! gcc -g -fsanitize=address,undefined -fno-sanitize-recover=undefined -I$T ${S[$n]} -o $O/$n 2>$O/$n.log; then echo "  does not compile: $(grep -m1 -E 'error|錯誤' $O/$n.log | sed "s#$R/##" | cut -c1-110)"; bad=1; continue; fi
  ASAN_OPTIONS=detect_leaks=1 timeout 60 $O/$n >$O/$n.out 2>&1; rc=$?
  grep -E "FAIL|PASS|checks failed" $O/$n.out | head -3
  grep -m1 -E "ERROR: |runtime error|SUMMARY" $O/$n.out | sed "s#$R/##" | cut -c1-140
  [ $rc != 0 ] && { echo "  exit $rc"; bad=1; }
done
exit $bad
