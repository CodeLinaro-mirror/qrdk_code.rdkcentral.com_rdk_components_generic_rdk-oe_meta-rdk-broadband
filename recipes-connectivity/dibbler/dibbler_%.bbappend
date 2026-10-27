FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
SRC_URI:append = " file://Dibbler_Client_Server_Logs_Redirect_To_RDKLOGS.patch"
ERROR_QA:remove = "patch-fuzz"
