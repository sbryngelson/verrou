export INSTALLPATH = $(shell bash ../installpath)
export BASH_ENV=$(INSTALLPATH)/env.sh
export SHELL=bash

# Test of the verrou command (launcher/verrou)
.PHONY: run_check clean
all: run_check

prog: prog.c
	gcc -O1 -o $@ $<
# otherwise run by valgrind at the first execution, with an additional output
	if [ "$$(uname)" = Darwin ]; then dsymutil $@; fi

run_check: prog
	./check.sh ./prog

clean:
	rm -rf prog out.* err.* fake_valgrind bin
