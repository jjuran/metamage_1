#!/usr/bin/env lvx

var not_ = "not "

# If `while` is parsed as beginning a new statement,
# then not_ is cleared to "" and the test passes.
# But if it's parsed as
#
#     (var n = 1) while (n-- do {...})
#
# then the loop body doesn't run and the test fails.

var n = 1
while n-- do
{
	not_ = ""
}

put "1..1"
put not_ "ok 1"
