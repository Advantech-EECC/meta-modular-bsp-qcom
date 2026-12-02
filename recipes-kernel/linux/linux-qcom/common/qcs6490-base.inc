SRC_URI:append = " \
    file://${MACHINE}.dts \
    file://eeprom.dtsi \
    file://hdmi.dtsi \
    file://helpers.dtsi \
    file://qcs6490-base.dtsi \
    file://rtc.dtsi \
    file://board.cfg \
    file://qcs6490-base.cfg \
    file://0011-Driver-NET-Add-advantech-s-rtl8211f-phy-led-setting.patch \
    ${@' '.join(['file://%s.dtso' % x for x in (d.getVar('DTBOS_EXTRA') or '').split()])} \
"

EXTRA_OEMAKE += "DTC_FLAGS=-@"

FIT_DTB_COMPATIBLE[qcom_qcs6490-iot-subtype5] := "${KERNEL_DEVICETREE_BASENAME} ${DTBOS_EXTRA}"

do_configure:prepend() {
    cp "${UNPACKDIR}/"*\.dts* "${S}/arch/arm64/boot/dts/qcom/"

    tgt="${S}/arch/arm64/boot/dts/qcom/Makefile"

    tag="+= ${KERNEL_DEVICETREE_BASENAME}.dtb"
    grep -q "$tag" "$tgt" || echo "dtb-\$(CONFIG_ARCH_QCOM) $tag" >>"$tgt"

    for di in ${DTBOS_EXTRA} ; do
        tag="+= $di.dtbo"
        grep -q "$tag" "$tgt" || echo "dtb-\$(CONFIG_ARCH_QCOM) $tag" >>"$tgt"
    done
}
