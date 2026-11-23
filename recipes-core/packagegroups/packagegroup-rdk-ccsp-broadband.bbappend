RDEPENDS:packagegroup-rdk-ccsp-broadband:append = " \
		${@bb.utils.contains('DISTRO_FEATURES', 'Wifi-test-suite', 'wifi-emulator', '', d)} \
                ${@bb.utils.contains('DISTRO_FEATURES', 'Disable_OTEL', '', 'opentelemetry-cpp', d)} \
                ${@bb.utils.contains('DISTRO_FEATURES', 'Disable_OTEL', '', 'rdk-otel-collector', d)} \
"
