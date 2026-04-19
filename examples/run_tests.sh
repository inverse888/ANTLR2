if [ $# -lt 1 ]; then echo "Usage: $0 <translator>"; exit 1; fi
TRANSLATOR="$1"; PASS=0; FAIL=0
echo "Положительные примеры (valid/):"
for file in examples/valid/*; do
    [ -f "$file" ] || continue
    $TRANSLATOR "$file" > /dev/null 2>&1
    if [ $? -eq 0 ]; then echo "  PASS  valid/$(basename "$file")"; ((PASS++)); else echo "  FAIL  valid/$(basename "$file")"; ((FAIL++)); fi
done
echo ""
echo "Негативные примеры (invalid/):"
for file in examples/invalid/*; do
    [ -f "$file" ] || continue
    $TRANSLATOR "$file" > /dev/null 2>&1
    if [ $? -ne 0 ]; then echo "  PASS  invalid/$(basename "$file")"; ((PASS++)); else echo "  FAIL  invalid/$(basename "$file")"; ((FAIL++)); fi
done
echo ""
echo "Итог: $PASS прошло / $FAIL упало / $((PASS+FAIL)) всего"
exit $FAIL