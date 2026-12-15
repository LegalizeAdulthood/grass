#!/bin/sh
settings=$(g.gisenv) || exit $?
eval "$settings"

COMBINE=${GISDBASE?}/${LOCATION_NAME?}/${MAPSET?}/COMBINE
mkdir -p "$COMBINE" || exit $?
cd "$COMBINE" || exit $?

exec "$GISBASE/etc/r.combine" "$@"
