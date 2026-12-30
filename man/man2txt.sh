#!/bin/sh
#
# Convert man pages to simple .txt files, for systems where man pages
# are not convenient (e.g. Windows).
#
# (Also tries to warn of '$Mdocdate' fields needing an update.)
#
# Requires: https://mandoc.bsd.lv/
#
set -eu

if ! command -v mandoc >/dev/null 2>&1 ; then
	echo "ERROR: The mandoc utility must be installed" >&2
	exit 1
fi

mkdir -p txt
for manpage in *.1 ; do
	mandoc -Tascii -I os=ScummTR "$manpage" | sed "s/.$(printf '\b')//g;" > "txt/${manpage%.1}.txt"
done

if ! command -v git >/dev/null 2>&1 || ! git rev-parse --verify HEAD >/dev/null 2>&1 ; then
	echo "WARNING: No Git or no Git repository: skipping the \$Mdocdate check..." >&2
	exit 0
fi

modified_files=$(git diff HEAD --name-only --relative --diff-filter=d -- './txt/*.txt')
if [ ! -z "$modified_files" ]; then
	# mandoc doesn't pad the day, but '%e' does (and '%-d' isn't in POSIX)
	current_date=$(LC_ALL=C LC_TIME=C date '+%B %e, %Y' | tr -s ' ')
	for file in $modified_files ; do
		if ! grep -qF "$current_date" -- "$file" ; then
			echo "WARNING: Possible missing \$Mdocdate update for: $file" >&2
		fi
	done
fi

exit 0
