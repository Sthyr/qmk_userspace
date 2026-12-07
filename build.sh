#!/usr/bin/env bash
# Compila el keymap sthyr (Silakka54), regenera la imagen y flashea las mitades.
# Uso: ./build.sh             -> compila, dibuja y flashea izquierda y derecha
#      ./build.sh --no-flash  -> solo compila y dibuja
#      ./build.sh left|right  -> compila, dibuja y flashea solo esa mitad
set -euo pipefail

KB=silakka54
KM=sthyr
DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$DIR"

sides=(left right)
case "${1:-}" in
    "") ;;
    --no-flash) sides=() ;;
    left|right) sides=("$1") ;;
    -h|--help) sed -n '2,5p' "$0"; exit 0 ;;
    *) echo "Opción desconocida: $1 (usa --help)" >&2; exit 1 ;;
esac

# Herramientas necesarias: qmk (compilar/flashear) y keymap (keymap-drawer).
for cmd in qmk keymap; do
    if ! command -v "$cmd" >/dev/null; then
        echo "Falta '$cmd'. Instálalo con: uv tool install ${cmd/keymap/keymap-drawer}" >&2
        exit 1
    fi
done

echo "==> Compilando $KB:$KM"
qmk compile -kb "$KB" -km "$KM"

echo "==> Generando imagen"
"$DIR/keymap-drawer/draw.sh"

# Con EE_HANDS cada mitad guarda su lado en la EEPROM: se graba con
# -bl uf2-split-left / uf2-split-right.
for side in "${sides[@]}"; do
    [ "$side" = left ] && mitad=izquierda || mitad=derecha
    echo
    echo "==> Mitad $mitad"
    read -rp "    Conecta SOLO la mitad $mitad por USB y presiona Enter... " _
    echo "    Ahora ponla en modo bootloader (aparece la unidad RPI-RP2)."
    qmk flash -kb "$KB" -km "$KM" -bl "uf2-split-$side"
done

echo
echo "Listo."
