#!/bin/sh
settings=$(g.gisenv) || exit $?
eval "$settings"

WEIGHT=${GISDBASE?}/${LOCATION_NAME?}/${MAPSET?}/WEIGHT
mkdir -p "$WEIGHT" || exit $?
cd "$WEIGHT" || exit $?

exec "$GISBASE/etc/r.weight" "$@"
