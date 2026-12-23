#!/bin/sh
# Firefox and Safari's engine (WebKit) for web_check.mts, on a machine with
# nix: Playwright's builds of them out of nixpkgs, with what they load at run
# time.  Nothing is installed: links into the store in build/browsers.
#
#   eval "$(port/tools/web_browsers.sh)"      # prints the variables the check reads
#
# $NIXPKGS: which nixpkgs (the registry's, unless it is given).
set -e
top=$(cd "$(dirname "$0")/../.." && pwd)
dir=$top/build/browsers
mkdir -p "$dir"
get() {                                    # NAME ATTRIBUTE: a link to it; its path
    nix build --extra-experimental-features 'nix-command flakes' -o "$dir/$1" "${NIXPKGS:-nixpkgs}#$2" >&2
    for l in "$dir/$1"*; do readlink -f "$l"; done | head -n 1
}
gst=
for p in gstreamer gst-plugins-base gst-plugins-good; do
    gst=$gst${gst:+:}$(get "$p" "gst_all_1.$p.out")/lib/gstreamer-1.0
done
cat <<END
export PLAYWRIGHT_CORE='$(get driver playwright-driver)'
export FIREFOX='$(get firefox playwright-driver.components.firefox)/firefox/firefox'
export WEBKIT='$(get webkit playwright-driver.components.webkit)/pw_run.sh'
export WEB_CHECK_LIBS='$(get glvnd libglvnd.out)/lib:$(get pulse libpulseaudio.out)/lib'
export PULSEAUDIO='$(get pulseaudio pulseaudio.out)/bin/pulseaudio'
export GST_PLUGIN_SYSTEM_PATH_1_0='$gst'
END
