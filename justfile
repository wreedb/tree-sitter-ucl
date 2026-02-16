default: regen

regen:
    tree-sitter generate

build: regen
    tree-sitter build


play: build
    tree-sitter build --wasm
    tree-sitter playground

clean:
    -rm -rf .zig-cache zig-out
    -rm -rf stage build .build .bld bld
    -rm -rf *.wasm *.so *.a *.o *.out

commit:
    convco commit -i

build-zig:
    zig build --release=safe

make-dist:
    mkdir -p dist
    cp -t dist -a \
    bindings \
    examples \
    externals \
    queries \
    src \
    .editorconfig \
    .version \
    build.zig \
    build.zig.zon \
    Cargo.toml \
    CMakeLists.txt \
    go.mod \
    grammar.js \
    justfile \
    Makefile \
    package.json \
    Package.swift \
    pom.xml \
    pyproject.toml \
    setup.py \
    tree-sitter.json
