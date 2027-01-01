#!/bin/bash
# Copyright (c) 2026 Mikhail Grushinskiy
# The private relief cache may only save time. Damaged, unexpected or missing
# content must leave no trace, and nothing may be uploaded to a public package.
# Set BBN_TEST_REGISTRY to an open registry to use it in place of the fake one.
set -euo pipefail
script=$(cd "$1" && pwd)/ci/relief-cache.sh
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
cd "$work"
mkdir -p bin registry/{blobs,manifests}
export REGISTRY="$work/registry" VISIBILITY="$work/visibility" REAL_CURL
REAL_CURL=$(command -v curl)
cat > bin/curl <<'MOCK'
#!/bin/bash
set -eu
printf '%s\n' "$*" >> "$REGISTRY/arguments"
arguments=("$@") method=GET output=/dev/stdout headers='' file=''
while (( $# )); do
    case $1 in
        --config) credentials=$(cat "$2"); shift ;;
        --request) method=$2; shift ;;
        --head) method=HEAD ;;
        --upload-file) method=PUT file=$2; shift ;;
        --data-binary) file=${2#@}; shift ;;
        --output) output=$2; shift ;;
        --dump-header) headers=1; shift ;;
        http*) url=$1 ;;
    esac
    shift
done
if [[ $url == */token\?* ]]; then
    [[ $credentials == *"Basic $(printf 'tester:secret-token' | base64 -w0)"* ]]
    echo '{"token":"secret-bearer"}'
    exit 0
fi
[[ $credentials == *'Bearer secret-bearer'* ]]
echo "$method ${url##*/v2/}" >> "$REGISTRY/requests"
if [[ ${BBN_TEST_REGISTRY:-} ]]; then
    # The credentials went to this script. An open registry needs none.
    for i in "${!arguments[@]}"; do
        if [[ ${arguments[i]} == --config ]]; then unset "arguments[i]" "arguments[i+1]"; break; fi
    done
    exec "$REAL_CURL" "${arguments[@]}"
fi
case "$method $url" in
    'HEAD '*/blobs/*) test -f "$REGISTRY/blobs/${url##*/}" ;;
    'GET '*/blobs/*|'GET '*/manifests/*)
        file="$REGISTRY/$(basename "$(dirname "$url")")/${url##*/}"
        test -f "$file" || exit 22
        cat "$file" > "$output" ;;
    'POST '*/blobs/uploads/)
        test "$headers"
        printf 'HTTP/2 202\r\nLocation: /v2/upload/1?state=x\r\n\r\n' ;;
    'PUT '*/v2/upload/1\?state=x\&digest=sha256:*)
        if [[ -e $REGISTRY/refuse ]]; then rm -f "$REGISTRY/refuse"; exit 22; fi
        digest=${url##*digest=}
        test "sha256:$(sha256sum "$file" | cut -d' ' -f1)" = "$digest"
        cp "$file" "$REGISTRY/blobs/$digest" ;;
    'PUT '*/manifests/*) cp "$file" "$REGISTRY/manifests/${url##*/}" ;;
    *) exit 3 ;;
esac
MOCK
cat > bin/gh <<'MOCK'
#!/bin/bash
test "$GH_TOKEN" = secret-token
test "$2" = /orgs/bareboat-necessities/packages/container/bbn-relief-sources
cat "$VISIBILITY"
MOCK
cat > bin/sleep <<'MOCK'
#!/bin/bash
if [[ $1 == 0.1 ]]; then exec /bin/sleep 0.1; fi
MOCK
chmod +x bin/*
export PATH="$work/bin:$PATH" GITHUB_ACTOR=tester BBN_RELIEF_REGISTRY="${BBN_TEST_REGISTRY:-https://registry.test}"
export BBN_RELIEF_LAYER_BYTES=100000 BBN_RELIEF_TRANSFERS=3 BBN_RELIEF_FREE_GIB=0
cache() { RELIEF_CACHE_TOKEN=${TOKEN-secret-token} bash "$script" "$@"; }
uploads() { grep -c '^PUT .*digest=' registry/requests || :; }
nothing() { [[ -z $(find . -maxdepth 1 -name "$1*" -print -quit) ]]; }

mkdir -p source/relief-v1/{copernicus-30-2021/11/3,gebco-2026} source/world-relief-v1
for i in {1..40}; do head -c $((i*997)) /dev/urandom > "source/relief-v1/copernicus-30-2021/11/3/$i.tif"; done
echo '-1' > source/relief-v1/gebco-2026/empty
head -c 350001 /dev/urandom > source/world-relief-v1/full.grid

# A public or unknown package receives the notice and nothing else.
for state in public ''; do
    echo "$state" > visibility
    if cache save crops-test source; then exit 1; fi
done
if grep -q 'manifests/crops-test' registry/requests; then exit 1; fi
(( $(uploads) <= 2 ))
if cache restore crops-test absent; then exit 1; fi
nothing absent

# An unchanged copy keeps every byte and name, and is not uploaded again.
echo private > visibility
touch registry/refuse
cache save crops-test source
cache restore crops-test copy
diff -r source copy
stored=$(uploads)
(( stored > 10 ))
touch copy/relief-v1/copernicus-30-2021/11/3/*
cache save crops-test copy
[[ $(uploads) == "$stored" ]]
nothing source.
nothing copy.

# Credentials never appear in a command line, which other processes can read.
if grep -E 'secret|c2VjcmV0|dGVzdGVy' registry/arguments; then exit 1; fi

if cache restore other-test absent; then exit 1; fi
if TOKEN='' cache restore crops-test absent; then exit 1; fi
if BBN_RELIEF_FREE_GIB=99999999 cache restore crops-test absent; then exit 1; fi
if cache restore '../name' absent; then exit 1; fi
if cache restore crops-test copy; then exit 1; fi
nothing absent
if [[ ${BBN_TEST_REGISTRY:-} ]]; then exit 0; fi

# Changed bytes, escaping paths and links must not reach the generator.
manifest=registry/manifests/crops-test
cp "$manifest" manifest
refuse() {
    if cache restore crops-test absent; then echo "Accepted $1" >&2; exit 1; fi
    nothing absent
    cp manifest "$manifest"
}
blob=registry/blobs/$(jq -r '.layers[-1].digest' manifest)
cp "$blob" blob
printf x >> "$blob"
refuse 'a damaged layer'
# Readable content alone is not enough. Its digest has to match too.
{ cat blob; zstd -cq < /dev/null; } > "$blob"
refuse 'an altered layer'
head -c 100 blob > "$blob"
refuse 'a short layer'
cp blob "$blob"
jq '.layers[-1].annotations={"org.bbn.path":"../escaped","org.bbn.offset":"0"}' manifest > "$manifest"
refuse 'an escaping path'
test ! -e escaped
jq '.layers|=.[1:]' manifest > "$manifest"
refuse 'an incomplete copy'
jq '.layers=[]' manifest > "$manifest"
refuse 'an empty copy'
echo '<html>' > "$manifest"
refuse 'something else'
mkdir links
ln -s /etc/passwd links/link
tar -cf - -C links link | zstd -cq > link.layer
digest=sha256:$(sha256sum link.layer | cut -d' ' -f1)
cp link.layer "registry/blobs/$digest"
jq --arg digest "$digest" '.layers+=[{digest:$digest}]' manifest > "$manifest"
refuse 'a link'
cache restore crops-test again
diff -r source again
