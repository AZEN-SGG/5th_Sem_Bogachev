# Typst >= 0.15; seminar 9 uses @preview/cetz:0.5.3 (downloaded on first build).
TYPST ?= typst

all: main.pdf

main.pdf: $(wildcard *.typ)
	$(TYPST) compile main.typ main.pdf

.PHONY: all
