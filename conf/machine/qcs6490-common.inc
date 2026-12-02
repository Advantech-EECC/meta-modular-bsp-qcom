OVERRIDES:append = ":tc956x-eths"

require conf/machine/rb3gen2-core-kit.conf

OVERRIDES:append = "${@':qli-gt-2-0' if bb.utils.vercmp_string_op(d.getVar('DISTRO_VERSION') or '0', '2.0', '>') else ''}"

DTBOS_EXTRA:append = " eeprom ethernet pmic rtc spi-nor uarts usb-host"
DTBOS_EXTRA:append:qli-gt-2-0 = " kodiak-el2-wo-wifi"

LINUX_QCOM_KERNEL_DEVICETREE = ""

KERNEL_DEVICETREE_BASENAME = "${MACHINE}"

KERNEL_DEVICETREE = " \
    qcom/${KERNEL_DEVICETREE_BASENAME}.dtb \
    ${@' '.join('qcom/%s.dtbo' % x for x in d.getVar('DTBOS_EXTRA').split())} \
"

# Required for the second Ethernet
MACHINE_ESSENTIAL_EXTRA_RRECOMMENDS:append = " kernel-module-realtek"

# Validation helpers
MACHINE_ESSENTIAL_EXTRA_RRECOMMENDS:append = " \
    i2c-tools \
    libgpiod \
    libgpiod-tools \
    pciutils \
    usbutils \
"

# Disable RMTFS service. Rationale: MPSS is disabled in the device tree
SYSTEMD_AUTO_ENABLE:pn-rmtfs = "disable"
