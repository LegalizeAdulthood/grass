#!/bin/sh

# what to do in case of user break:
exitprocedure()
{
    echo "User break!" >&2
    #cleanup
    exit 1
}

# shell check for user break (signal list: trap -l)
trap exitprocedure INT QUIT TERM

case ${1-} in
    ""|-help|help|-h|--help)
        echo "Usage: v.in.dxf3d.sh dxf=name line1=name line2=name"
        echo "Import DXF contour geometry and elevations as GRASS line attributes."
        exit 0
        ;;
esac

if [ -z "${GISBASE-}" ]; then
    echo "You must be in GRASS to run this program." >&2
    exit 1
fi

# evaluate arguments
DXF=
LINE1=
LINE2=
for i do
    case $i in
        dxf=*) DXF=${i#dxf=} ;;
        line1=*) LINE1=${i#line1=} ;;
        line2=*) LINE2=${i#line2=} ;;
        *)
            echo "Unrecognized option: $i" >&2
            echo "Options: dxf=name line1=name line2=name" >&2
            exit 1
            ;;
    esac
done

if [ -z "$DXF" ] || [ -z "$LINE1" ] || [ -z "$LINE2" ]; then
    echo "Usage: v.in.dxf3d.sh dxf=name line1=name line2=name" >&2
    exit 1
fi

case $DXF in
    *.dxf) ;;
    *) DXF=$DXF.dxf ;;
esac
PREFIX=${DXF##*/}
PREFIX=${PREFIX%.dxf}

# execute conversion
v.in.dxf "dxf=$DXF" "lines=$LINE1,$LINE2" || exit $?
v.in.dxf3d "dxf=$DXF" "lines=$LINE1,$LINE2" || exit $?
v.support "map=$PREFIX.$LINE1" option=build || exit $?
v.support "map=$PREFIX.$LINE2" option=build
