SUMMARY = "Platform HAL"
HOMEPAGE = "https://github.com/rdkcentral/rdkb-halif-platform"

LICENSE = "Apache-2.0"
LIC_FILES_CHKSUM = "file://LICENSE;md5=175792518e4ac015ab6696d16c4f607e"

SRC_URI = "git://github.com/rdkcentral/rdkb-halif-platform.git;protocol=https;branch=main"
SRCREV = "e1df08ec473532db47a2e3a5a16832cd2a4060a7"


S = "${UNPACKDIR}/${PN}-${PV}"

CFLAGS:append = " -I=${includedir}/ccsp "

do_install () {
   install -d ${D}/usr/include/ccsp
   install -m 0644 ${S}/include/platform_hal.h ${D}/usr/include/ccsp
}

FILES:${PN} = " \
/usr/include/ccsp \
"
