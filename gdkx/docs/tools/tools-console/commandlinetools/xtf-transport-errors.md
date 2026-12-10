---
author: aablackm
title: "XTF transport errors"
description: "Lists the XTF-specific errors that can be returned by any of the remote console tools or XTF APIs."
ms.assetid: 32fc1dda-bd77-bde5-bd4f-a336c0566515
kindex:
- XTF Transport Errors
- remote console tool errors
- errors, remote console tool
- Error Codes, XTF transport errors
- E_AGENT_PROHIBITED
- E_EXTENSION_NOT_FOUND
- E_SESSION_NOT_FOUND
- E_SESSION_NOT_FOUND
- E_OPERATION_NOT_FOUND
- E_SERVER_AGENT_FAILURE
- E_EXTENSION_FAILURE
- E_EXTENSION_REDIRECT
- E_UNEXPECTED_MSG_DISCONNECT
- E_UNEXPECTED_MSG_SESSION_REQ
- E_UNEXPECTED_MSG_SESSION_RESP
- E_UNEXPECTED_MSG_CLOSE_SESSION
- E_UNEXPECTED_MSG_ONEWAY
- E_UNEXPECTED_MSG_BEGIN
- E_UNEXPECTED_MSG_MORE
- E_UNEXPECTED_MSG_END
- E_UNEXPECTED_SEND_ERROR
- E_INCOMPLETE_BUFFER_SEND
- E_COULD_NOT_CONNECT
- E_COULD_NOT_OPEN_PORT
- E_UNEXPECTED_SERVER_SOCKET
- E_UNEXPECTED_EXCHANGE_ID
- E_REDIRECT_NOT_SPECIFIED
- E_INVALID_REDIRECT_FORMAT
- E_UNEXPECTED_HEADER_MISSING
- E_SOCKET_CLOSED
- E_INCOMPLETE_BUFFER_RECEIVE
- E_UNEXPECTED_JSON_TRANSLATION
- E_JSON_BODY_FORMAT
- E_DISCONNECT_RECEIVED
- E_CLOSE_SESSION_RECEIVED
- E_SESSION_CLOSED
- E_HOST_IP_NOT_AVAILABLE
- E_NO_IPADDRESS_IN_CONNSTR
- E_INVALID_VM_TARGET
- E_HANDLER_EXITED
- E_SYS_HOST_UNRECEIVED
- E_INVALID_SESSION_KEY
- E_OPERATION_ID_OUT_OF_RANGE
- E_TITLE_VM_NOT_AVAILABLE
- E_SYSTEM_NOT_READY
- E_PROTOCOL_MISMATCH
- transport errors, remote console tool
- 0x8C1101FF, transport error
- 0x8C1101FE, transport error
- 0x8C1101FD, transport error
- 0x8C1101FC, transport error
- 0x8C1101FB, transport error
- 0x8C1101F9, transport error
- 0x8C1101F8, transport error
- 0x8C1101FA, transport error
- 0x8C1102FF, transport error
- 0x8C1102FE, transport error
- 0x8C1102FD, transport error
- 0x8C1102FC, transport error
- 0x8C110201, transport error
- 0x8C110202, transport error
- 0x8C110203, transport error
- 0x8C110204, transport error
- 0x8C110301, transport error
- 0x8C110302, transport error
- 0x8C110303, transport error
- 0x8C110304, transport error
- 0x8C110305, transport error
- 0x8C110306, transport error
- 0x8C110307, transport error
- 0x8C110308, transport error
- 0x8C110309, transport error
- 0x8C11030A, transport error
- 0x8C11030B, transport error
- 0x8C110401, transport error
- 0x8C110402, transport error
- 0x8C110403, transport error
- 0x8C110404, transport error
- 0x8C110405, transport error
- 0x8C110406, transport error
- 0x8C110407, transport error
- 0x8C110408, transport error
- 0x8C110409, transport error
- 0x8C11040A, transport error
- 0x8C11040B, transport error
- 0x8C11040C, transport error
- 0x8C11040D, XTF API / remote console tool error
- 0x8C11040E, transport error
- 0x8D16018C, transport error
- 0x8D16018D, transport error
- 0x8D16018F, transport error
- Xbox services, XTF transport errors
- Xbox services, configuration
ms.topic: article
edited: 10/23/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XTF transport errors
   
  
This topic lists the XTF-specific errors that can be returned by the remote console tools and XTF APIs. This list doesn't contain all possible error codes.  

| HRESULT| Message ID| Error text| Action| 
| --- | --- | --- | --- | 
| 0x8C1101FF| E_PROTOCOL_MISMATCH| Protocol mismatch between PC and devkit.| There's a version mismatch between the server software and this application. You need to update your client and/or server to ensure that both are up to date.| 
| 0x8C1101FE| E_AGENT_PROHIBITED| The remote agent is prohibited.| None.| 
| 0x8C1101FD| E_EXTENSION_NOT_FOUND| The specified extension was not found.| The required service on the console isn't available. Verify that your console has been set up as a Development Kit and activated.| 
| 0x8C1101FC| E_SESSION_NOT_FOUND| The specified session was not found.| None.| 
| 0x8C1101FB| E_OPERATION_NOT_FOUND| The specified operation was not found.| The required service on the console isn't available. Verify that your console has been set up as a devkit and activated.| 
| 0x8C1101F9| E_SERVER_AGENT_FAILURE| The remote agent encountered an error.| None.| 
| 0x8C1101F8| E_EXTENSION_FAILURE| The remote extension encountered an error.| None.| 
| 0x8C1101FA| E_EXTENSION_REDIRECT| The remote extension was redirected.| None.| 
| 0x8C1102FF| E_UNEXPECTED_MSG_DISCONNECT| Unexpected message type received.| None.| 
| 0x8C1102FE| E_UNEXPECTED_MSG_SESSION_REQ| Unexpected message type received.| None.| 
| 0x8C1102FD| E_UNEXPECTED_MSG_SESSION_RESP| Unexpected message type received.| None.| 
| 0x8C1102FC| E_UNEXPECTED_MSG_CLOSE_SESSION| Unexpected message type received.| None.| 
| 0x8C110201| E_UNEXPECTED_MSG_ONEWAY| Unexpected message type received.| None.| 
| 0x8C110202| E_UNEXPECTED_MSG_BEGIN| Unexpected message type received.| None.| 
| 0x8C110203| E_UNEXPECTED_MSG_MORE| Unexpected message type received.| None.| 
| 0x8C110204| E_UNEXPECTED_MSG_END| Unexpected message type received.| None.| 
| 0x8C110301| E_UNEXPECTED_SEND_ERROR| An unexpected send error occurred.| None.| 
| 0x8C110302| E_INCOMPLETE_BUFFER_SEND| An unexpected send error occurred.| None.| 
| 0x8C110303| E_COULD_NOT_CONNECT| Failed to connect to the specified devkit.| No connection could be made to the target console. Verify the specified HostName or IP address. Check the firewall, the network settings, and the ability to ping the console.| 
| 0x8C110304| E_COULD_NOT_OPEN_PORT| Failed to open the specified port.| The Xbox tool server doesn't appear to be running on the Xbox console. Verify that it's operational, and then try again.| 
| 0x8C110305| E_UNEXPECTED_SERVER_SOCKET| An unexpected transport error occurred.| None.| 
| 0x8C110306| E_UNEXPECTED_EXCHANGE_ID| An unexpected transport error occurred.| None.| 
| 0x8C110307| E_REDIRECT_NOT_SPECIFIED| An unexpected transport error occurred.| None.| 
| 0x8C110308| E_INVALID_REDIRECT_FORMAT| An unexpected transport error occurred.| None.| 
| 0x8C110309| E_UNEXPECTED_HEADER_MISSING| An unexpected transport error occurred.| None.| 
| 0x8C11030A| E_SOCKET_CLOSED| Connection closed.| None.| 
| 0x8C11030B| E_INCOMPLETE_BUFFER_RECEIVE| A message was not completely received before timeout.| The request to the Xbox console has timed out. Verify your connection to the server, and then try again.| 
| 0x8C110401| E_UNEXPECTED_JSON_TRANSLATION| An unexpected message was received.| None.| 
| 0x8C110402| E_JSON_BODY_FORMAT| An unexpected message was received.| None.| 
| 0x8C110403| E_DISCONNECT_RECEIVED| The session with the console was closed.| None.| 
| 0x8C110404| E_CLOSE_SESSION_RECEIVED| The session with the console was closed.| None.| 
| 0x8C110405| E_SESSION_CLOSED| The session with the console was closed.| None.| 
| 0x8C110406| E_HOST_IP_NOT_AVAILABLE| Unrecognized error.| None.| 
| 0x8C110407| E_NO_IPADDRESS_IN_CONNSTR| No devkit address supplied.| To specify a console address, run [xbconnect](./xbconnect.md) or use the <b>/X</b> switch.| 
| 0x8C110408| E_INVALID_VM_TARGET| The VM target in the devkit address is not valid.| None.| 
| 0x8C110409| E_HANDLER_EXITED| Unrecognized error.| None.| 
| 0x8C110410| E_MESSAGE_TIMED_OUT| An operation timed out waiting for a response from the console.| Retry the action.| 
| 0x8C110411| E_SYSTEM_IS_UPDATING| The console is taking a system update. | Please wait for the console to finish the update. | 
| 0x8C11040A| E_SYS_HOST_UNRECEIVED| Unrecognized error.| None.| 
| 0x8C11040B| E_INVALID_SESSION_KEY| Access to this console is limited and requires specifying the correct key to access.| You must supply the correct access key for this console. You can reset the access key in the <b>Developer Settings</b> page on the console.| 
| 0x8C11040C| E_OPERATION_ID_OUT_OF_RANGE| Unrecognized error.| None.| 
| 0x8C11040D| E_TITLE_VM_NOT_AVAILABLE| Title is not running on target console.| Start the title, and then retry the command.| 
| 0x8C11040E| E_SYSTEM_NOT_READY| The system has not finished booting. Retry the command after a short wait.| The remote transport listener is up and running. However, it detects that the system is still starting. Many fundamental services aren't yet ready. The remote transport listener waits until the system has reached a certain minimum point of readiness before allowing incoming requests. Otherwise, the results are unpredictable.| 
| 0x8C11040F| E_UNNECESSARY_SESSION_KEY| An unnecessary session key was received.| None.| 
| 0x8C110500| E_XBTPLINK_INVALID_ADDRESS| XBTPLink was unable to determine the address of the peer socket.| Retry the operation.|
| 0x8C110501| E_XBTPLINK_CONNECT_PACKET_FAILED| XBTPLink didn't immediately receive a connect response with a wait time of 0.| Ensure that XBTPLink is configured for the target, and then retry the operation.|
| 0x8C110502| E_XBTPLINK_CONNECT_INVALID_DATA| XBTPLink received invalid data for a connect response.| Retry the operation.|
| 0x8C110504| E_XBTPLINK_ACCEPT_WAIT_FAILED| An error occurred while waiting on an event for an incoming XBTPLink connection.| Retry the operation.|
| 0x8C110505| E_XBTPLINK_ACCEPT_INVALID_DATA| XBTPLink received invalid accept data in a connect request packet.| Retry the operation.|
| 0x8C110506| E_XBTPLINK_ACCEPT_SEND_FAILED| XBTPLink failed to send connect packet response to remote host.| Retry the operation.|
| 0x8C110507| E_XBTPLINK_UNKNOWN_SOCKET_TYPE| XBTPLink cannot determine the XBTPLink handle type.| Retry the operation.|
| 0x8C110508| E_XBTPLINK_INIT_PREVIOUSLY_FAILED| XBTPLink initialization previously failed, calls cannot be made to XBTPLink APIs.| Ensure that [XbtpLinkSvc.exe](./xbtplinksvc.md) is enabled, retry the operation, and then restart [XbtpLinkSvc.exe](./xbtplinksvc.md).|
| 0x8C110509| E_XBTPLINK_INIT_FAILED_IOCP_INIT| XBTPLink I/O Completion Port creation failed.| Retry the operation.|
| 0x8C11050A| E_XBTPLINK_INIT_FAILED_THREAD_INIT| XBTPLink worker thread creation failed.| Retry the operation. If this condition persists, check the memory usage of the computer.|
| 0x8C11050B| E_XBTPLINK_SOCKET_INITIALIZED| The provided XBTPLink handle is already connected or listening.| Retry the operation.|
| 0x8C11050C| E_XBTPLINK_DEV_OPEN_FAILED| XBTPLink channel initialization failed, unable to open device object.| Ensure that [XbtpLinkSvc.exe](./xbtplinksvc.md) is enabled and running, retry the operation, and then restart [XbtpLinkSvc.exe](./xbtplinksvc.md).|
| 0x8C11050D| E_XBTPLINK_DEV_IOCP_FAILED| XBTPLink channel initialization failed when binding the I/O Completion Port for the handle.| Retry the operation.|
| 0x8C11050F| E_XBTPLINK_SOCKET_INIT_SEND_FAILED| XBTPLink channel initialization failed while attempting to send the initial connect packet.| Retry the operation.|
| 0x8C110510| E_XBTPLINK_SOCKET_INIT_RECV_FAILED| XBTPLink channel initialization failed when attempting to receive the connect packet response.| Retry the operation.|
| 0x8C110511| E_XBTPLINK_INIT_ROUTING_SVC_FAIL| The XBTPLink service failed to start.| Ensure that [XbtpLinkSvc.exe](./xbtplinksvc.md) is enabled, software dependencies are located next to the executable, and the executable is able to run. Retry the operation.|
| 0x8C110512| E_XBTPLINK_ROUTING_NOT_SETUP| Initialization of the XBTPLink routing engine failed.| Ensure that [XbtpLinkSvc.exe](./xbtplinksvc.md) is enabled, software dependencies are located next to the executable, and the executable is able to run. Retry the operation.|
| 0x8C110514| E_XBTPLINK_PAYLOAD_OVERFLOW| A packet payload overflow was encountered.| Retry the operation.|
| 0x8C110515| E_XBTPLINK_ROUTING_DISABLED| Local XBTPLink routing service disabled.| Ensure that [XbtpLinkSvc.exe](./xbtplinksvc.md) is enabled: [XbtpLinkSvc.exe](./xbtplinksvc.md) /enable:service|
| 0x8C110516| E_XBTPLINK_NO_ROUTE_TO_HOST| Cannot connect to remote host.| Ensure that a network path is accessible to the remote host, and then retry the operation.|
| 0x8C110517| E_XBTPLINK_ROUTE_DISCONNECT| Remote host route disconnected.| Ensure that a network path is accessible to the remote host, and then retry the operation.|
| 0x8C110518| E_XBTPLINK_PEER_CLOSED| Remote host closed connection. The connection was closed by the remote host.| None.|
| 0x8C110519| E_XBTPLINK_SEND_AFTER_SHUTDOWN| Attempt to send data after shutdown. Indicates an internal programming error for XBTPLink API usage.| None.|
| 0x8C11051A| E_XBTPLINK_NO_TARGET_PORT| No target port listening on host. No application is listening on the XBTPLink virtual port provided.| None. |
| 0x8C11051B| E_XBTPLINK_BAD_PACKET| Packet header was corrupted.| Retry the operation.|
| 0x8C11051C| E_XBTPLINK_UNKNOWN_ERROR| An unknown XBTPLink error occurred.| Retry the operation.|
| 0x8C11051D| E_XBTPLINK_INVALID_HANDLE| XBTPLink was passed a bad handle. Indicates an internal programming error for XBTPLink API usage.| Retry the operation.|
| 0x8C111101| E_VSI_NOGAMEOS| The Game OS must be running to support debug operations.| |
| 0x8C111102| E_VSI_OLDGAMEOS| This Game OS does not support direct debugging or VS2022.| Upgrade the Game OS.|
| 0x8C111103| E_VSI_PREVIEWGAMEOS| This game OS contains a preview of direct debugging and is not supported.| Upgrade the game OS to the March 2022 GDK or later.|
| 0x8C111104| E_VSI_INCOMPATIBLEDEBUGGERPROTOCOL| This game OS does not support direct debugging or Visual Studio 2022.| Upgrade the game OS to the March 2022 GDK or later.|
| 0x8D160100| E_XTFAPP_PACKAGE_NOT_REGISTERED| The package is not registered on the console.| This occurs if the game that you're trying to query isn't installed on the console that you're connected to.| 
| 0x8D160101| E_XTFAPP_PACKAGE_NOT_FOUND| The package was not found.| Check the path or package name.| 
| 0x8D160102| E_XTFAPP_PACKAGE_INVALID| The package is invalid, or contains invalid features.| Check that the package is a valid Xbox One package.| 
| 0x8D160103| E_XTFAPP_PACKAGE_SIGNATURE_INVALID| The package doesn't appear to have a valid signature.|  | 
| 0x8D160104| E_XTFAPP_PACKAGE_MISSING_REQUIRED_FILE| The package is missing a required file.| Check the package contents.| 
| 0x8D160105| E_XTFAPP_PACKAGE_CORRUPT | The package appears to be corrupt. | Check the package.| 
| 0x8D160106| E_XTFAPP_PACKAGE_MANIFEST_INVALID| The package's appxmanifest appears to be invalid. | Run this command again by using the **/VM** flag to enable detailed manifest validation.| 
| 0x8D160107| E_XTFAPP_PACKAGE_REMOVE_FAILED| The package could not be removed. | Verify that the package is installed.| 
| 0x8D160108| E_XTFAPP_PACKAGE_INSTALL_CONFLICT| The content id of the package differs from the content id of the currently registered package. | Uninstall the existing package first.| 
| 0x8D160109| E_XTFAPP_PACKAGE_IN_USE| The package could not be accessed because it is in use by the system. | Retry the operation, or restart the console.| 
| 0x8D16010A| E_XTFAPP_PACKAGE_ENCRYPTION_INVALID| The package does not appear to have a valid encryption.|  | 
| 0x8D16010B| E_XTFAPP_PACKAGE_DOWNGRADE| The package could not be installed because a higher version of this package is already installed.|  | 
| 0x8D16010C| E_XTFAPP_PACKAGE_ALREADY_EXISTS| The package being installed already exists. | Uninstall the existing package first.| 
| 0x8D16010D| E_XTFAPP_PACKAGE_UPDATE_CONFLICT| The package being updated does not exist or there is a contentid or encryption mismatch. | Check that the package can be updated.| 
| 0x8D16010E| E_XTFAPP_PACKAGE_MOUNT_REF_COUNT| Installation of this package has failed. | You must restart this console before attempting another installation.| 
| 0x8D16010F| E_XTFAPP_PACKAGE_SYM_LINK| One or more installed packages have become corrupted. | You should factory-reset this console.| 
| 0x8D160110| E_XTFAPP_PACKAGE_DEPLOY_TYPE_INVALID| The package was not deployed with folder based deployment.| Use [xbapp](./xbapp.md) uninstall to remove the package.| 
| 0x8D160111| E_XTFAPP_PACKAGE_MISSING_GAMEOS| Unable to find a Game OS for this package. | Ensure that ERA.xvd is included in the package contents.| 
| 0x8D160112| E_XTFAPP_DISK_FULL| The package could not be installed because there is not enough storage on the console.|  | 
| 0x8D160113| E_XTFAPP_PACKAGE_REGISTRATION_FAILED| Registration of the package failed. It is possible this is due to a bad or inaccessible appxmanifest or other registration files. | Verify that all files are available, and then run this command again by using the **/VM** flag to enable detailed manifest validation.| 
| 0x8D160120| E_XTFAPP_APPLICATION_NOT_FOUND| The application was not found. Please check the app id for accuracy.|  | 
| 0x8D160121| E_XTFAPP_APPLICATION_ID_INVALID| The application parameter is missing or invalid.|  | 
| 0x8D160122| E_XTFAPP_APPLICATION_EXITED_BEFORE_ACTIVATION_COMPLETE| The application has exited or crashed before completing activation.|  | 
| 0x8D160123| E_XTFAPP_APPLICATION_TIMED_OUT| The application did not complete activation in the required time.|  | 
| 0x8D160124| E_XTFAPP_APPLICATION_EXITED_BEFORE_PROCESS_START| The application did not start properly. | Verify that the executable and its dependencies are valid and that the executable initializes the application model.| 
| 0x8D160130| E_XTFAPP_PLM_MISMATCHED_IDENTIFIER| The package name specified is not in the expected format. | Ensure that the correct package name is passed in.| 
| 0x8D160131| E_XTFAPP_PLM_STATE_CHANGE_INVALID| The package is not in a valid state to make the requested transition.|  | 
| 0x8D160132| E_XTFAPP_PLM_PACKAGE_TYPE_INVALID| The requested operation is not valid for this package type.|  | 
| 0x8D160133| E_XTFAPP_PLM_PLATFORM_NOT_READY| The operation failed because the console cannot process app requests at this time. | Restart the console, and then try again.| 
| 0x8D160134| E_XTFAPP_PLM_EXEMPT| The target package is exempt from this operation.|  | 
| 0x8D160135| E_XTFAPP_PLM_APP_SWITCH_FAILED| The attempt to switch apps failed.|  | 
| 0x8D160136| E_XTFAPP_PLM_REQUIRES_DEBUGGING| This operation requires debug mode. See '[xbapp](./xbapp.md) debug /?' for more information.|  | 
| 0x8D160137| E_XTFAPP_PLM_REQUIRES_NO_DEBUGGING| This operation cannot be performed under debug mode. See '[xbapp](./xbapp.md) nodebug /?' for more information.|  | 
| 0x8D160138| E_XTFAPP_PLM_NOT_ACTIVE| The package does not appear to be currently running.|  | 
| 0x8D160139| E_XTFAPP_PLM_REGISTRY| The registry on your console appears to be corrupted. | Restart the console, and then try again. If this error persists, use 'xbcleanup /F' to factory-reset your console.| 
| 0x8D16013A| E_XTFAPP_PLM| An unexpected error occurred. | Restart the console, and then try again.| 
| 0x8D16013B| E_XTFAPP_PLM_DEBUG_TERMINATE| The package must be terminated before changing debug mode.|  | 
| 0x8D16013C| E_XTFAPP_PLM_STATE_CHANGE_TIMEOUT| The operation timed out while waiting for the application to reach the desired state. | To view the state of the application, use '[xbapp](./xbapp.md) query'.| 
| 0x8D16013D| E_XTFAPP_PLM_PACKAGE_TERMINATED| The application terminated. This may be the result of an application crash or suspend handler timeout. | Refer to the xbWatson output for further details.|
| 0x8D160150| E_XTFAPP_XBL_TITLE_CONFIG| The application failed because of an error in the Xbox services configuration. | Verify the application's Xbox services configuration.| 
| 0x8D160151| E_XTFAPP_XBL_TITLE_CONFIG_ACCESS| The application failed because Xbox services rejected the title. | Verify the application's Xbox services configuration and that you or this console have access to the title.| 
| 0x8D160152| E_XTFAPP_XBL_TITLE_CONFIG_UNKNOWN| The application failed because the title is not configured in Xbox services. | Verify the application's Xbox services configuration.| 
| 0x8D160153| E_XTFAPP_XBL_SYSTEM_UPDATE_REQUIRED| This console needs to be updated to the latest recovery before you can install this package. | Install the latest recovery from GDNP, and then try again.| 
| 0x8D160154| E_XTFAPP_MULTIPLE_PACKAGES_IN_FAMILY| Multiple installed packages have the same package family name.|  | 
| 0x8D160160| E_XTFAPP_LICENSE| Licensing failed for an unknown reason. | Verify the package's Xbox services configuration. Verify both your console's local configuration and your Xbox services configuration.| 
| 0x8D160161| E_XTFAPP_LICENSE_CONTENT_NOT_CONFIGURED| Licensing failed because a license is not configured in Xbox services.| Verify the package's Xbox services configuration.| 
| 0x8D160162| E_XTFAPP_LICENSE_SERVICE| Licensing failed because of an Xbox service error.| Wait, and then try again later.| 
| 0x8D160163| E_XTFAPP_LICENSE_SERVICE_INTERFACE| Licensing failed because the console requested the license incorrectly. | Verify that your console is properly configured.| 
| 0x8D160164| E_XTFAPP_LICENSE_CONTENT_NOT_OWNED| Licensing failed because no current user nor this console own the content. | Purchase the content.| 
| 0x8D160165| E_XTFAPP_LICENSE_REGION| Licensing failed because it is not available in this geographic region. | Change your location to a valid region.| 
| 0x8D160166| E_XTFAPP_LICENSE_CONTENT_REQUIRES_USER| Licensing failed because it requires a user to be signed in. | Sign a user in who's entitled to the content.| 
| 0x8D160167| E_XTFAPP_LICENSE_CONCURRENCY| Licensing failed because too many licenses are currently being used.|  | 
| 0x8D160168| E_XTFAPP_LICENSE_CONTENT_CONFIGURATION| Licensing failed because of an error in the Xbox services configuration. | Verify the package's Xbox services configuration.| 
| 0x8D160169| E_XTFAPP_LICENSE_ROOT| Licensing failed because the console does not have a usable user or console root license and could not acquire one.|  | 
| 0x8D16016A| E_XTFAPP_OUT_OF_DISK_SPACE| There is not enough disk space on your console. | Free up some space, and then try again.| 
| 0x8D160170| E_XTFAPP_MISSING_DEPENDENCY| Failed to resolve one or more dependencies. | Check the appxmanifest for PackageDependency nodes. Please ensure that all stated dependencies (such as vclibs, WinJS, and package-specific) are installed before attempting to deploy the package.| 
| 0x8D160171| E_XTFAPP_BAD_STORAGE_DEVICE| Failed to find the specified storage device. | Please ensure that the device is valid and correctly attached to the console before attempting to deploy the package.| 
| 0x8D160172| E_XTFAPP_INVALID_SPECIFIERS| Failed to find one or more of the supplied specifiers in the target package.| Please verify that your specifiers are correct, and then try again.| 
| 0x8D160173| E_XTFAPP_XRFSSVC_EXEC_FAILED| Failed to execute XrfsSvc.exe.| Please verify that XrfsSvc.exe exists and is in the current executable path.| 
| 0x8D160174| E_XTFAPP_XRFSSVC_PATH_INVALID| XrfsSvc.exe could not determine the appropriate full path based on the path provided.| Please provide the absolute path of the folder for registration.| 
| 0x8D160175| E_XTFAPP_XRFSSVC_PATH_OVERFLOW| XrfsSvc.exe is configured to allow too many paths.| Please manually remove some paths in XrfsSvc.exe, perhaps adding a common base path to replace multiple entries.| 
| 0x8D160176| E_XTFAPP_XRFSSVC_NO_COMPUTER_NAME| Could not determine the computer name, which is required for xbtp:// registrations.| | 
| 0x8D160177| E_XTFAPP_XRFSSVC_ERROR_OTHER| Unexpected XrfsSvc.exe error.| Please verify that XrfsSvc.exe matches the current Gaming eXtensions Development Kit (GXDK) and that the paths that are provided for registration are correct.| 
| 0x8D160178| E_XTFAPP_LICENSINGOVERRIDE| There was an error reading the licensing override file.| Please verify that debug_licensing_overrides.xml is properly formatted XML and that all GUID values are in the proper {00000000-0000-0000-0000-000000000000} format.| 
| 0x8D160179| E_XTFAPP_PACKAGE_NO_IDENTITY_IN_GAME_CONFIG| Failed to find sufficient identity information from a [MicrosoftGame.config](../reference\system\microsoftgameconfig\elements/gc-microsoftgameconfig-toc.md) file to register.| Please ensure that the .config file is present with the Identity node populated and at least one executable is specified to register this package.| 
| 0x8D16017A| E_XTFAPP_PACKAGE_EXECUTABLE_IN_GAME_CONFIG_MISSING| One or more executable files specified by the [MicrosoftGame.config](../reference\system\microsoftgameconfig\elements/gc-microsoftgameconfig-toc.md) file are missing.| Please ensure that any executable files that are specified are present in the source folder.| 
| 0x8D16017B| E_XTFAPP_GAME_MISSING_GAMEOS| Unable to find the Game OS for this package.| Please ensure that GameOs.xvd is included in the package contents or cached on your console and that this file matches the version that's specified in your [MicrosoftGame.config](../reference\system\microsoftgameconfig\elements/gc-microsoftgameconfig-toc.md) file.| 
| 0x8D16017C| E_XTFAPP_DEST_EXCEEDS_MAX_PATH| The destination path for one or more files exceeds the current maximum allowed length of 260 characters.| Please shorten the file paths or use a shorter relative deployment folder for your root path via the <b>/f</b> parameter to deployment.| 
| 0x8D160182| E_XTFAPP_CLIENT_FILE_COPY_SHARING_VIOLATION| Sharing violation while trying to copy a file on the PC.| Please ensure all files are accessible and not currently being used by any other process.| 
| 0x8D160184| E_XTFAPP_NETWORK_SHARE_NOT_FOUND| The specified folder was not found for registration. This could be due to DNS issues or an incorrect path.| Please verify that the path is valid and accessible to the console. We recommend updating the HOSTS file as a workaround for this DNS issue. This can be accomplished with the [xbUpdateHosts.exe](./xbupdatehosts.md) tool. For details, see its documentation.| 
| 0x8D160185| E_XTFAPP_RFPC_NO_CONFIG_OR_MANIFEST| The specified folder does not contain an AppXManifest.xml or [MicrosoftGame.config](../reference\system\microsoftgameconfig\elements/gc-microsoftgameconfig-toc.md) file and cannot be registered.| None.| 
| 0x8D160186| E_XTFAPP_LOCAL_RUN_FROM_PC_PATH_NOT_FOUND| The specified local folder does not exist.| None.| 
| 0x8D160187| E_XTFAPP_PACKAGE_NO_EXECUTABLES| The specified folder does not contain any executables.|  | 
| 0x8D160188| E_XTFAPP_GAME_INVALID_GAMEOS_FILE| Failed to query information about the requested GameOs.xvd. The GameOs.xvd could have become corrupted or has incorrect signing. | Please use '[XbProvision.exe](./xbprovision.md) list' to inspect any cached GameOs.xvd versions and remove the cached version with 'XbProvision.exe remove four_part_version'.| 
| 0x8D160189| E_XTFAPP_INVALID_DEVICE_FAMILY| All TargetDeviceFamily attribute values are incompatible with the hardware being targeted. | Please ensure that all TargetDeviceFamily attribute values are properly configured in the [MicrosoftGame.config](../reference\system\microsoftgameconfig\elements/gc-microsoftgameconfig-toc.md) executable elements.| 
| 0x8D16018A| E_XTFAPP_GAME_INVALID_ERA_FILE| Failed to query information from the provided ERA.xvd. The ERA.xvd could have become corrupted or has incorrect signing. | Please ensure that the ERA.xvd file for your title is correct. If necessary, replace it.| 
| 0x8D16018B| E_XTFAPP_PACKAGE_APPXMANIFEST_NOT_ALLOWED| A game with a [MicrosoftGame.config](../reference\system\microsoftgameconfig\elements/gc-microsoftgameconfig-toc.md) file cannot contain an AppXManifest.xml. | Please delete the AppXManifest.xml file, and then try again.| 
| 0x8D16018C| E_XTFAPP_RESTORE_NOT_FOUND| A restore point was not found for this application. | Please ensure that this application was previously saved by using 'xbapp save'. | 
| 0x8D16018D| E_XTFAPP_DIRECTORY_NOT_FOUND| The provided directory was not found. | Please ensure that the directory exists. | 
| 0x8D16018F| E_XTFAPP_EXECUTABLE_NOT_FOUND| The executable file was not found. | Please ensure that the executable exists. |
| 0x8D160190| E_XTFAPP_PROFILING_MODE_ENABLED| Debug memory is enabled while trying to save the Game OS state. | Ensure that profiling mode is disabled. |
| 0x8D160191| E_XTFAPP_NON_PACKAGED_INSTALL| Saving the Game OS state is only compatible with packaged installation. | Ensure that the title is installed in a package. |
| 0x8D160192| E_XTFAPP_MSIX_NOT_SUPPORTED | Installing UWP packages using GDK package installation is not supported. | Please install this package via Windows Device Portal. | 
| 0x8D160193| E_XTFAPP_SUSPEND_REQUIRES_PRESENT | The package cannot be suspended until it makes an initial present. |  | 
| 0x8D160194| E_XTFAPP_INVALID_SYMLINK | The directory being deployed contains one or more invalid symlinks. | Please ensure each symlink references an accessible location. | 
| 0x8D160195| E_XTFAPP_INVALID_LICENSING | Failed to install package signed with a submission license. Submission licenses should only be used for a package that is submitted to certification. | Please ensure you build your package without the /L parameter to enable sideloading of the package. | 
| 0x8D160196| E_XTFAPP_NO_SIMPLIFIED_DEFAULT_USER | Launching this title requires a default user to be set via the tools and signed in, due to using the simplified user model. | A default user can be specified either in Xbox Manager via the 'Auto sign in user' setting or by using 'XbConfig.exe DefaultUser'. See the documentation on the simplified user model for more details. | 
| 0x8D160197| E_XTFAPP_GAME_INVALID_GAMETOOLS_FILE | Failed to query information about the requested GameCoreDevTools.xvd. The GameCoreDevTools.xvd could have become corrupted or has incorrect signing. | | 
| 0x8D160198| E_XTFRUN_RECEIVE_TIMED_OUT | The remote run timed out waiting for more output from the console. | Ensure you can still communicate with the console and try the run again. | 
| 0x8D160199| E_XTFAPP_PATH_TOO_LONG | The given path is longer than MAX_PATH characters. | | 
| 0x8D16019A| E_XTFAPP_DISK_CACHE_BUSY | The target console is already caching files in another session.| Wait for it to finish and try again.| 
| 0x8D16019B| E_XTFAPP_OVERLAY_ENABLED | The overlay folder is enabled while trying to save the game OS state.| Please ensure the overlay folder is disabled.| 
| 0x8D160FFF| E_XTFAPP_UNEXPECTED| An unexpected error has occurred.| | 

 
## See Also

[Error lookup (xberror.exe)](./xberror.md)  

[Deploying your title to your Xbox Development Kit](../../../gdk-dev/console-dev/dev-kits/concepts/deployment.md)  



