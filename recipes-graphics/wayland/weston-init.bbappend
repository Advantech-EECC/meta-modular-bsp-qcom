# Workaround for disabling HW acceleration in qli-2.1
# (in qli-2.0 the GPU firmware gets loaded properly, but not in qli-2.1, yet)

AOM5721_PIXMAN_CONF = "${systemd_system_unitdir}/weston.service.d/zz-aom5721-pixman.conf"
FILES:${PN}:append:aom5721 = " ${AOM5721_PIXMAN_CONF}"

do_install:append:aom5721() {
    if [ "${DISTRO}" = "qcom-distro" ] && [ "${DISTRO_VERSION}" = "2.1" ]
    then
        install -d "${D}${systemd_system_unitdir}/weston.service.d"
        cat > "${D}${AOM5721_PIXMAN_CONF}" <<'EOF'
[Service]
ExecStart=
ExecStart=/usr/bin/weston --modules=systemd-notify.so --renderer=pixman
EOF
    fi
}
