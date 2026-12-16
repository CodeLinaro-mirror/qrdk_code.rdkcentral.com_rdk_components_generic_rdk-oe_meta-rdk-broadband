# For custom build verification in sprint:
#     Update SRCREV_pn of specific component in this .inc file
#         Example: SRCREV_pn-ccsp-adv-security = "1234abcd"
#     and mention 'nobranch=1' for the same component in generic-branch.inc
# (or)
#     Update feature branch for specific component in generic-branch.inc
#         Example: BRANCH_ccsp_adv_security = "branch=feature/RDKB-12345"

#######################################################################
# Below mentioned SRCREV is not applicable for sprint builds
#######################################################################
SRCREV_ccsp_adv_security = "07b8bf43ac6c1fa69aef284a20e786df5b4d7b38"
SRCREV_ccsp_cm_agent = "c6d0debef7f58eaeea38385b1992a73dded257a7"
SRCREV_ccsp_common_library = "aa967a24134f6b479e917c11f03f74a548ac16f7"
SRCREV_ccsp_cr = "d3e8a053f2d7c98f22fc6439c1c05f5ce5921040"
SRCREV_ccsp_dmcli = "0dd50e21170950d07a9e431986d981d130526baf"
SRCREV_ccsp_eth_agent = "fc770cfaf5a2d3d2717764c51a59c141484d628a"
SRCREV_ccsp_gwprovapp = "27246f281ee85a94a68c7b11c4ab099ac1c8c38b"
SRCREV_ccsp_gwprovapp_ethwan = "5133ed4745360a13261225eb244f04e647ccc2f0"
SRCREV_ccsp_home_security = "1685fabcb18a549514740facc22499cdca59d5bf"
SRCREV_ccsp_hotspot = "0b550bc606810e3f75dfd6d548f1cba7492cd62a"
SRCREV_ccsp_hotspot_kmod = "2bc70e75caa2c4adea65e8122ea41276d514a95f"
SRCREV_ccsp_lm_lite = "fc936eb135ccff3b670730af73d2847b843b8784"
SRCREV_ccsp_misc = "4458d3b2dcc2bef0838dc5fec9a4d132640d1e7c"
SRCREV_ccsp_moca = "b6f028b9fc183bf3f3e84163f3012eb7598ef25a"
SRCREV_ccsp_mta_agent = "a8479e78a6a928bb9b7dff3c551af8f33e2a4f7e"
SRCREV_ccsp_p_and_m = "25a49f7d24c48da9c09c35b9d598c600026310e2"
SRCREV_ccsp_psm = "c9e0a1f41a1d76cce3bd9781d017b280e6680860"
SRCREV_ccsp_snmp_pa = "8edcd9d613e2be7e95cd5a4d3e32c8903ec5e69a"
SRCREV_ccsp_tr069_pa = "abd750e9f983952dd24cd52a19f317362253ad33"
SRCREV_ccsp_webui_bci_jst = "27c6a94815b9dd7bf430926f3ae07c6f588d8e51"
SRCREV_ccsp_webui_bci_php = "27c6a94815b9dd7bf430926f3ae07c6f588d8e51"
SRCREV_ccsp_webui_jst = "30baa31220b84d9c5935e7748b4f319b657137bc"
SRCREV_ccsp_webui_php = "30baa31220b84d9c5935e7748b4f319b657137bc"
SRCREV_ccsp_xconf = "6af22e47ea3ef0b67f0e2789fa18242d84e5fc85"
SRCREV_ccsp_xdns = "431cb14d53e7aaf0f6ae291084cf1165b0637dea"
SRCREV_core_net_lib = "f97cbca860c5195854a0a7ac7cd58ce809d0a151"
SRCREV_halinterface = "56bb2bde5e702d45dac2ddca7e1711d6bc2e834a"
SRCREV_hardware_abstraction_layer = "543b1edb7bfadf331347329bd54a811c0a4ee09d"
SRCREV_harvester = "cca758d76e0d683e806a8585847145bfc358577e"
SRCREV_json_hal_lib = "f25aa7981cd33a1aa7773e4079bb6f071bfa9bce"
SRCREV_jst = "3b48c7bc901742f36a9cdf210eeaa6048d02ce9c"
SRCREV_lanmanager = "aa42d810ce60c80071eefbc9347e528f5f4589af"
SRCREV_notify_comp = "0285bfcb0879352f875f02ef9596417b859d5787"
SRCREV_ovs_agent = "4805e783866720a9e11d37c37f916eed9f24e835"
SRCREV_powermgr = "6ae00b767f01e59e616459f3bf15c5a1c04855d9"
SRCREV_rdk_fwupgrade_manager = "6f6f2770842651c0fa86108d160b4f11eafd5d42"
SRCREV_rdk_cellularmanager = "b22775eb119e26f0997eda2ed4189f3a0f2ba814"
SRCREV_start_parodus = "69e91806a5106aa5dfda6364585442da6ecc60a3"
SRCREV_test_and_diagnostic = "1f1300608ab5e5115a36ddd8b0f2fa6991c733f6"
SRCREV_utopia = "4d4a4948af28b78c9c1c27d16720efebe6232e77"
SRCREV_sysint-broadband = "db7024d407758b3a65723d7cb682c6d4fd7d9fec"
SRCREV_ccsp-dhcp-mgr = "ce9602ad54434bf8d277e933401935d50acf3423"
SRCREV_parodus2ccsp = "9094d28c92c3fb47f9b9434b28d2d88fb2a9ff0b"
SRCREV_parodus2ccsp_phase1 = "d26d16eb4a85348404259178a48bfcdc49830463"
SRCREV_mqttcm = "284aa564217af913d1af6461afea883c50e18728"

def srcrev_for_branch(d, default_rev):
    branch = d.getVar('PROJECT_BRANCH', True) or ''
    distro_features = d.getVar('DISTRO_FEATURES', True) or ''

    if 'custom_branch_verification' in distro_features:
        return '${AUTOREV}'
    if 'sprint' in branch:
        return '${AUTOREV}'
    return default_rev

def parodus2ccsp_srcrev(d):
    distro_features = d.getVar('DISTRO_FEATURES', True) or ''
    if 'webconfig_phase1' in distro_features:
        return srcrev_for_branch(d, d.getVar('SRCREV_parodus2ccsp_phase1', True))
    return srcrev_for_branch(d, d.getVar('SRCREV_parodus2ccsp', True))

#######################################################################
# Update SRCREV_pn here for custom build verification in sprint
#######################################################################
SRCREV_pn-ccsp-adv-security = "${@srcrev_for_branch(d, '${SRCREV_ccsp_adv_security}')}"
SRCREV_pn-ccsp-cm-agent = "${@srcrev_for_branch(d, '${SRCREV_ccsp_cm_agent}')}"
SRCREV_pn-ccsp-common-library = "${@srcrev_for_branch(d, '${SRCREV_ccsp_common_library}')}"
SRCREV_pn-ccsp-common-library-native = "${SRCREV_pn-ccsp-common-library}"
SRCREV_pn-ccsp-cr = "${@srcrev_for_branch(d, '${SRCREV_ccsp_cr}')}"
SRCREV_pn-ccsp-dmcli = "${@srcrev_for_branch(d, '${SRCREV_ccsp_dmcli}')}"
SRCREV_pn-ccsp-eth-agent = "${@srcrev_for_branch(d, '${SRCREV_ccsp_eth_agent}')}"
SRCREV_pn-ccsp-gwprovapp = "${@srcrev_for_branch(d, '${SRCREV_ccsp_gwprovapp}')}"
SRCREV_pn-ccsp-gwprovapp-ethwan = "${@srcrev_for_branch(d, '${SRCREV_ccsp_gwprovapp_ethwan}')}"
SRCREV_pn-ccsp-home-security = "${@srcrev_for_branch(d, '${SRCREV_ccsp_home_security}')}"
SRCREV_pn-ccsp-hotspot = "${@srcrev_for_branch(d, '${SRCREV_ccsp_hotspot}')}"
SRCREV_pn-ccsp-hotspot-kmod = "${@srcrev_for_branch(d, '${SRCREV_ccsp_hotspot_kmod}')}"
SRCREV_pn-ccsp-lm-lite = "${@srcrev_for_branch(d, '${SRCREV_ccsp_lm_lite}')}"
SRCREV_pn-ccsp-misc = "${@srcrev_for_branch(d, '${SRCREV_ccsp_misc}')}"
SRCREV_pn-ccsp-moca = "${@srcrev_for_branch(d, '${SRCREV_ccsp_moca}')}"
SRCREV_pn-ccsp-mta-agent = "${@srcrev_for_branch(d, '${SRCREV_ccsp_mta_agent}')}"
SRCREV_pn-ccsp-p-and-m = "${@srcrev_for_branch(d, '${SRCREV_ccsp_p_and_m}')}"
SRCREV_CcspPsm_pn-ccsp-psm = "${@srcrev_for_branch(d, '${SRCREV_ccsp_psm}')}"
SRCREV_pn-ccsp-snmp-pa = "${@srcrev_for_branch(d, '${SRCREV_ccsp_snmp_pa}')}"
SRCREV_pn-ccsp-tr069-pa = "${@srcrev_for_branch(d, '${SRCREV_ccsp_tr069_pa}')}"
SRCREV_pn-ccsp-webui-bci-jst = "${@srcrev_for_branch(d, '${SRCREV_ccsp_webui_bci_jst}')}"
SRCREV_pn-ccsp-webui-bci-php = "${@srcrev_for_branch(d, '${SRCREV_ccsp_webui_bci_php}')}"
SRCREV_pn-ccsp-webui-jst = "${@srcrev_for_branch(d, '${SRCREV_ccsp_webui_jst}')}"
SRCREV_pn-ccsp-webui-php = "${@srcrev_for_branch(d, '${SRCREV_ccsp_webui_php}')}"
SRCREV_pn-ccsp-xconf = "${@srcrev_for_branch(d, '${SRCREV_ccsp_xconf}')}"
SRCREV_pn-ccsp-xdns = "${@srcrev_for_branch(d, '${SRCREV_ccsp_xdns}')}"
SRCREV_pn-core-net-lib = "${@srcrev_for_branch(d, '${SRCREV_core_net_lib}')}"
SRCREV_pn-halinterface = "${@srcrev_for_branch(d, '${SRCREV_halinterface}')}"
SRCREV_bridgeutilhal_pn-hal-bridgeutil = "${@srcrev_for_branch(d, '${SRCREV_hardware_abstraction_layer}')}"
SRCREV_cmhal_pn-hal-cm-generic = "${@srcrev_for_branch(d, '${SRCREV_hardware_abstraction_layer}')}"
SRCREV_dhcpv4hal_pn-hal-dhcpv4c-generic = "${@srcrev_for_branch(d, '${SRCREV_hardware_abstraction_layer}')}"
SRCREV_eponhal_pn-hal-epon-generic = "${@srcrev_for_branch(d, '${SRCREV_hardware_abstraction_layer}')}"
SRCREV_ethswhal_pn-hal-ethsw-generic = "${@srcrev_for_branch(d, '${SRCREV_hardware_abstraction_layer}')}"
SRCREV_firewallhal_pn-hal-firewall-generic = "${@srcrev_for_branch(d, '${SRCREV_hardware_abstraction_layer}')}"
SRCREV_mocahal_pn-hal-moca-generic = "${@srcrev_for_branch(d, '${SRCREV_hardware_abstraction_layer}')}"
SRCREV_msomgmthal_pn-hal-mso-mgmt-generic = "${@srcrev_for_branch(d, '${SRCREV_hardware_abstraction_layer}')}"
SRCREV_mtahal_pn-hal-mta-generic = "${@srcrev_for_branch(d, '${SRCREV_hardware_abstraction_layer}')}"
SRCREV_platformhal_pn-hal-platform-generic = "${@srcrev_for_branch(d, '${SRCREV_hardware_abstraction_layer}')}"
SRCREV_vlanhal_pn-hal-vlan-generic = "${@srcrev_for_branch(d, '${SRCREV_hardware_abstraction_layer}')}"
SRCREV_wifihal_pn-hal-wifi-generic = "${@srcrev_for_branch(d, '${SRCREV_hardware_abstraction_layer}')}"
SRCREV_pn-harvester = "${@srcrev_for_branch(d, '${SRCREV_harvester}')}"
SRCREV_pn-json-hal-lib = "${@srcrev_for_branch(d, '${SRCREV_json_hal_lib}')}"
SRCREV_pn-jst = "${@srcrev_for_branch(d, '${SRCREV_jst}')}"
SRCREV_pn-lanmanager = "${@srcrev_for_branch(d, '${SRCREV_lanmanager}')}"
SRCREV_pn-notify-comp = "${@srcrev_for_branch(d, '${SRCREV_notify_comp}')}"
SRCREV_pn-ovs-agent = "${@srcrev_for_branch(d, '${SRCREV_ovs_agent}')}"
SRCREV_pn-powermgr = "${@srcrev_for_branch(d, '${SRCREV_powermgr}')}"
SRCREV_pn-rdk-fwupgrade-manager = "${@srcrev_for_branch(d, '${SRCREV_rdk_fwupgrade_manager}')}"
SRCREV_pn-rdk-cellularmanager = "${@srcrev_for_branch(d, '${SRCREV_rdk_cellularmanager}')}"
SRCREV_pn-start-parodus = "${@srcrev_for_branch(d, '${SRCREV_start_parodus}')}"
SRCREV_pn-test-and-diagnostic = "${@srcrev_for_branch(d, '${SRCREV_test_and_diagnostic}')}"
SRCREV_pn-utopia = "${@srcrev_for_branch(d, '${SRCREV_utopia}')}"
SRCREV_pn-ccsp-dhcp-mgr = "${@srcrev_for_branch(d, '${SRCREV_ccsp-dhcp-mgr}')}"
SRCREV_sysintbroadband_pn-sysint-broadband = "${@srcrev_for_branch(d, '${SRCREV_sysint-broadband}')}"
SRCREV_pn-parodus2ccsp = "${@parodus2ccsp_srcrev(d)}"
SRCREV_pn-mqttcm = "${@srcrev_for_branch(d, '${SRCREV_mqttcm}')}"
