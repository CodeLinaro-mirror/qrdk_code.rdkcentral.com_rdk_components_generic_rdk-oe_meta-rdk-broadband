SUMMARY = "WEI - Wifi Experience Index Application"

LICENSE = "Apache-2.0"
LIC_FILES_CHKSUM = "file://LICENSE;md5=86d3f3a95c324c9479bd8986968f4327"

# To trigger builds, change the SRC_URI to point to forked version in github with correct BRANCH where
# the changes are merged before creating a pull request to github.com/rdk-gdcs/wei

SRC_URI = "git://github.com/rdk-gdcs/wei.git;protocol=https;branch=main;name=wei"

SRCREV_wei = "6a15c89be842bec89dd1c2201caa017c371d3cf7"

SRCREV_FORMAT = "wei"
PV = "${RDK_RELEASE}+git${SRCPV}"

S = "${WORKDIR}/git"

inherit autotools pkgconfig systemd ${@bb.utils.contains("DISTRO_FEATURES", "kirkstone", "python3native", "pythonnative", d)} breakpad-logmapper

DEPENDS = "rdk-wifi-halif  telemetry rbus ccsp-one-wifi-libwebconfig libsyswrapper jansson webconfig-framework libev openssl"
DEPENDS_append = " ${@bb.utils.contains('DISTRO_FEATURES', 'systemd', 'systemd', '', d)}"

CFLAGS += " -Wall -Werror -Wextra -Wno-implicit-function-declaration -Wno-type-limits -Wno-unused-parameter -Wno-enum-conversion\
            -I${STAGING_INCDIR}/ccsp -I=${includedir}/rbus -DWIFI_HAL_VERSION_3"

CFLAGS_append = " -Wno-format-overflow -Wno-format-truncation -Wno-tautological-compare -Wno-stringop-truncation -fcommon"
CFLAGS_append = " ${@bb.utils.contains('DISTRO_FEATURES', 'safec',  ' `pkg-config --cflags libsafec`', '-fPIC', d)}"
CFLAGS_append = " ${@bb.utils.contains('DISTRO_FEATURES', 'safec', '', ' -DSAFEC_DUMMY_API', d)}"
CFLAGS_append = " -flto -Wno-error=lto-type-mismatch"

CFLAGS_append_kirkstone = " -Wno-deprecated-declarations"

CFLAGS_append = "${@' -DWEI_WEBUI' if d.getVar('WEI_WEBUI_FLAG') == '1' else ''}"
CXXFLAGS_append = "${@' -DWEI_WEBUI' if d.getVar('WEI_WEBUI_FLAG') == '1' else ''}"

LDFLAGS_append = " ${@bb.utils.contains('DISTRO_FEATURES', 'dbus_support', '-ldbus-1', '-lrbus', d)} "
LDFLAGS_append = " ${@bb.utils.contains('DISTRO_FEATURES', 'safec', ' `pkg-config --libs libsafec`', '', d)}"
LDFLAGS_remove = " ${@bb.utils.contains('DISTRO_FEATURES', 'safec', ' -lsafec-3.5 ', '', d)}"
LDFLAGS_append_dunfell = " ${@bb.utils.contains('DISTRO_FEATURES', 'safec', ' -lsafec-3.5.1 ', '', d)}"
LDFLAGS_append_kirkstone = " ${@bb.utils.contains('DISTRO_FEATURES', 'safec', ' -lsafec ', '', d)}"
LDFLAGS_append = " -ltelemetry_msgsender -flto -Wno-error=lto-type-mismatch"

LDFLAGS_append = " \
    -lrbus \
    -lwifi_math_utils \
    -lstdc++ \
"


do_compile() {
    oe_runmake -C source
}

do_install() {
    install -d ${D}/usr/ccsp/wei
    oe_runmake -C source DESTDIR=${D} install
    install -m 755 ${S}/scripts/wei_start -t ${D}/usr/ccsp/wei
    install -d ${D}${systemd_unitdir}/system
    install -D -m 0644 ${S}/wei.service ${D}${systemd_unitdir}/system/

    if [ "${WEI_WEBUI_FLAG}" = "1" ]; then
        install -d ${D}/usr/share/wei/www
        install -m 0644 ${S}/source/utils/webserver/data/index.html ${D}/usr/share/wei/www/
        install -m 0644 ${S}/source/utils/webserver/data/lq.js      ${D}/usr/share/wei/www/
        # Keep /www/data for runtime JSON output written by the daemon
        install -d ${D}/www/data
    fi
}

FILES_${PN} = "${bindir}/wei"
FILES_${PN}_append += "${prefix}/ccsp/wei/wei_start"
FILES_${PN}_append += "${systemd_unitdir}/system/wei.service"
FILES_${PN}_append += "${@' /usr/share/wei/www/index.html /usr/share/wei/www/lq.js /www /www/data' if d.getVar('WEI_WEBUI_FLAG') == '1' else ''}"

SYSTEMD_SERVICE_${PN} = "${@bb.utils.contains('DISTRO_FEATURES', 'systemd', 'wei.service', '', d)}"
ERROR_QA_remove_morty = "la"

# Breakpad processname and logfile mapping
