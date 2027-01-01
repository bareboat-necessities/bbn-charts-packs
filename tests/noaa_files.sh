#!/bin/bash
# Copyright (c) 2026 Mikhail Grushinskiy
# Lists and charts of the stored NOAA release always belong together. Copies of
# different days, old releases and failures must never become a stored release.
set -euo pipefail
source=$(cd "$1" && pwd)
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
cd "$work"
mkdir -p ci native bin tools store cdn
cp "$source/ci/noaa-files.sh" ci/
printf '%040d\n' 1 > generator.sha
# Two charts. The newer archive holds one more update of the first.
base64 -d > cdn/old.zip <<'ZIP'
UEsDBBQAAgAIAAAAIVxGvwJYFgAAABcAAAAeAAAARU5DX1JPT1QvVVMxQUFBQUEvVVMxQUFBQUEuMDAwq5ALDTZ0BAE9AwMDeRN5A3kjAyMzAFBLAwQKAAIAAAAAACFcUnZE8wIAAAACAAAAHgAAAEVOQ19ST09UL1VTMUFBQUFBL1VTMUFBQUFBLjAwMXUKUEsDBBQAAgAIAAAAIVwUMYcOFgAAABcAAAAeAAAARU5DX1JPT1QvVVMyQkJCQkIvVVMyQkJCQkIuMDAwq5ALDTZyAgE9AwMDeXN5Y3kjAyMzAFBLAQIeAxQAAgAIAAAAIVxGvwJYFgAAABcAAAAeAAAAAAAAAAAAAACkgQAAAABFTkNfUk9PVC9VUzFBQUFBQS9VUzFBQUFBQS4wMDBQSwECHgMKAAIAAAAAACFcUnZE8wIAAAACAAAAHgAAAAAAAAABAAAApIFSAAAARU5DX1JPT1QvVVMxQUFBQUEvVVMxQUFBQUEuMDAxUEsBAh4DFAACAAgAAAAhXBQxhw4WAAAAFwAAAB4AAAAAAAAAAAAAAKSBkAAAAEVOQ19ST09UL1VTMkJCQkJCL1VTMkJCQkJCLjAwMFBLBQYAAAAAAwADAOQAAADiAAAAAAA=
ZIP
base64 -d > cdn/new.zip <<'ZIP'
UEsDBBQAAgAIAAAAIVxGvwJYFgAAABcAAAAeAAAARU5DX1JPT1QvVVMxQUFBQUEvVVMxQUFBQUEuMDAwq5ALDTZ0BAE9AwMDeRN5A3kjAyMzAFBLAwQKAAIAAAAAACFcUnZE8wIAAAACAAAAHgAAAEVOQ19ST09UL1VTMUFBQUFBL1VTMUFBQUFBLjAwMXUKUEsDBAoAAgAAAAAAIVxSdkTzAgAAAAIAAAAeAAAARU5DX1JPT1QvVVMxQUFBQUEvVVMxQUFBQUEuMDAydQpQSwMEFAACAAgAAAAhXBQxhw4WAAAAFwAAAB4AAABFTkNfUk9PVC9VUzJCQkJCQi9VUzJCQkJCQi4wMDCrkAsNNnICAT0DAwN5c3ljeSMDIzMAUEsBAh4DFAACAAgAAAAhXEa/AlgWAAAAFwAAAB4AAAAAAAAAAAAAAKSBAAAAAEVOQ19ST09UL1VTMUFBQUFBL1VTMUFBQUFBLjAwMFBLAQIeAwoAAgAAAAAAIVxSdkTzAgAAAAIAAAAeAAAAAAAAAAEAAACkgVIAAABFTkNfUk9PVC9VUzFBQUFBQS9VUzFBQUFBQS4wMDFQSwECHgMKAAIAAAAAACFcUnZE8wIAAAACAAAAHgAAAAAAAAABAAAApIGQAAAARU5DX1JPT1QvVVMxQUFBQUEvVVMxQUFBQUEuMDAyUEsBAh4DFAACAAgAAAAhXBQxhw4WAAAAFwAAAB4AAAAAAAAAAAAAAKSBzgAAAEVOQ19ST09UL1VTMkJCQkJCL1VTMkJCQkJCLjAwMFBLBQYAAAAABAAEADABAAAgAQAAAAA=
ZIP
export STORE="$work/store" CDN="$work/cdn"
cat > ci/relief-cache.sh <<'MOCK'
#!/bin/bash
set -eu
test "$RELIEF_CACHE_TOKEN" = secret-token
test "$BBN_CACHE_PACKAGE" = bbn-noaa-sources
echo "$1 $2" >> "$STORE/log"
if [[ -e $STORE/unavailable-$1 ]]; then exit 1; fi
case $1 in
    restore) test ! -e "$3"; test -d "$STORE/$2" && cp -r "$STORE/$2" "$3" ;;
    save) rm -rf "${STORE:?}/$2"; cp -r "$3" "$STORE/$2" ;;
esac
MOCK
cat > native/bbn-pack <<'MOCK'
#!/bin/bash
set -eu
test -z "${RELIEF_CACHE_TOKEN:-}"
case $1 in
    noaa-lists)
        mkdir -p "$2"
        for list in ENCProdCat_19115.xml ENCProdCat.xml; do cat "$CDN/lists" > "$2/$list"; done ;;
    noaa-verify)
        cmp -s "$2/ENCProdCat.xml" "$3" || exit 1
        cat "$2/ENCProdCat.xml" ;;
    *) exit 2 ;;
esac
MOCK
cat > bin/chartplotter <<'MOCK'
#!/bin/bash
set -eu
test "$1 $3" = '--cache-dir --download-noaa-usa'
cp "$CDN/index" "$2/noaa/catalog-v1.txt"
unzip -qq -o "$2/noaa/All_ENCs.incoming" -d "$2/noaa"
rm "$2/noaa/All_ENCs.incoming"
touch "$2/noaa/All_ENCs.incoming.lock"
MOCK
cat > tools/curl <<'MOCK'
#!/bin/bash
set -eu
while (( $# )); do
    case $1 in
        --header) encoding=${2#Accept-Encoding: }; shift ;;
        --output) output=$2; shift ;;
    esac
    shift
done
echo "download $encoding" >> "$STORE/log"
test -e "$CDN/$encoding" || exit 22
cp "$CDN/$encoding" "$output"
MOCK
cat > tools/gh <<'MOCK'
#!/bin/bash
set -eu
test "$GH_TOKEN" = secret-token
path=/orgs/bareboat-necessities/packages/container/bbn-noaa-sources/versions
if [[ $2 == "$path?per_page=100" ]]; then
    jq -r "$4" "$STORE/versions"
else
    test "$2 $3" = '-X DELETE'
    echo "delete ${4#"$path/"}" >> "$STORE/log"
fi
MOCK
chmod +x native/* bin/* tools/*
export PATH="$work/tools:$PATH"
noaa() { RELIEF_CACHE_TOKEN=secret-token bash ci/noaa-files.sh "$@" > output 2>&1; }
logged() { tr '\n' ',' < store/log; rm -f store/log; }
clean() { [[ -z $(find . -maxdepth 1 -name '.noaa-*') ]]; }
listed() { printf 'US1AAAAA %s\nUS2BBBBB 7.3\n' "$1" | tee cdn/lists > cdn/index; }
echo '[]' > store/versions

# No release is stored yet.
if noaa lists noaa-lists; then exit 1; fi
rm store/log

# Only the third copy of the archive has the update that the lists name.
listed 4.2
cp cdn/old.zip cdn/identity
cp cdn/new.zip cdn/br
noaa refresh noaa-lists
grep -Fxq '1 of 2 charts differ from the lists' output
grep -Fxq '0 of 2 charts differ from the lists' output
log=$(logged)
[[ $log =~ ^'download identity,download gzip,download br,save noaa-charts-'[0-9a-f]{12}',save noaa-lists,'$ ]]
clean
charts=$(find store -maxdepth 1 -name 'noaa-charts-*')
test -s "$charts/ENC_ROOT/US1AAAAA/US1AAAAA.002"
[[ -z $(find "$charts" -name '*.lock') ]]

noaa lists restored
noaa charts restored charts
diff -r "$charts" charts
cp -r restored trial
echo trial > trial/stored
noaa charts trial trial-charts
diff -r charts trial-charts
[[ $(logged) == *"download identity,download gzip,download br," ]]
clean
[[ $(bash ci/noaa-files.sh checksum restored) == "$(bash ci/noaa-files.sh checksum noaa-lists)" ]]
echo x >> restored/ENCProdCat.xml
[[ $(bash ci/noaa-files.sh checksum restored) != "$(bash ci/noaa-files.sh checksum noaa-lists)" ]]
# Other lists never get these charts.
if noaa charts restored other; then exit 1; fi
test ! -e other
rm -r restored charts

# Another generator can write another index. An old release is not used either.
printf '%040d\n' 2 > generator.sha
if noaa lists restored; then exit 1; fi
test ! -e restored
if noaa charts noaa-lists charts; then exit 1; fi
printf '%040d\n' 1 > generator.sha
echo "$(($(date +%s)-9*86400)) $(< generator.sha)" > store/noaa-lists/stored
if noaa lists restored; then exit 1; fi
test ! -e restored
echo "$(date +%s) $(< generator.sha)" > store/noaa-lists/stored
noaa lists restored
rm -r restored
rm store/log

# Nothing replaces the stored release unless lists, charts and index agree.
cp -r store before
refused() {
    if noaa refresh noaa-lists; then exit 1; fi
    [[ $(logged) != *save* ]]
    diff -r before store
    clean
}
listed 4.3
refused
listed 4.1
echo other > cdn/index
refused
listed 4.1
rm cdn/identity cdn/br
refused
cp cdn/old.zip cdn/identity
printf '%s' 'not an archive' > cdn/br
listed 4.2
refused

# Lists follow their charts, so failed charts leave the earlier lists.
listed 4.1
touch store/unavailable-save
if noaa refresh noaa-lists; then exit 1; fi
[[ $(logged) =~ 'save noaa-charts-'[0-9a-f]{12},$ ]]
rm store/unavailable-save
diff -r before store

# Releases go once no build can use them. The marker, the current lists and the
# current charts stay, however old they are.
current=$(cat noaa-lists/ENCProdCat_19115.xml noaa-lists/ENCProdCat.xml generator.sha | sha256sum | cut -c1-12)
jq -n --arg current "noaa-charts-$current" '[
    [100,30,"privacy-check"],[101,30,"noaa-lists"],[102,30,$current],[103,30,"noaa-charts-0123456789ab"],
    [104,11],[105,9,"noaa-charts-ba9876543210"],[106,9],[107,0,"noaa-charts-aaaaaaaaaaaa"] |
    {id:.[0],created_at:(now-.[1]*86400 | floor | todate),metadata:{container:{tags:.[2:]}}}]' > store/versions
noaa refresh noaa-lists
[[ $(logged) == *"save noaa-charts-$current,save noaa-lists,delete 103,delete 104," ]]
if RELIEF_CACHE_TOKEN='' bash ci/noaa-files.sh lists restored > /dev/null 2>&1; then exit 1; fi
