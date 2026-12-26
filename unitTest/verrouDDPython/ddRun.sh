#!/bin/bash
DIR=$1
# python3 is a launcher on macOS
if [ "$(uname)" = Darwin ]; then TRACE=--trace-children=yes; fi
verrou $TRACE --rounding-mode=downward  trace_verrou_task.py ./Muller.py > $DIR/res.dat

