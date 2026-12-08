set lazy

build:
    make

run: build
    ./bin/rayditor

dev:
    ENV=develop make
    ./bin/rayditor

format:
    clang-format -i --style=file --verbose ./src/*

clean:
    make clean

fresh: clean build
