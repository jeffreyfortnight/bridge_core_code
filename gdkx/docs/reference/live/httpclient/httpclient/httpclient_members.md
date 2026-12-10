---
author: XBL
title: "httpClient (contents)"
description: HttpClient API
kindex: httpClient
ms.author: tculotta
ms.topic: navigation
security: public
edited: 00/00/0000
applies-to: pc-gdk
---

# httpClient  

  
## Functions  

| Function | Description |  
| --- | --- |  
| [HCAddCallRoutedHandler](../reference\live\httpclient\httpclient\functions/hcaddcallroutedhandler.md) | Adds a callback to be invoked on intermediate http calls in order to debug or trace the traffic. |  
| [HCAddWebSocketRoutedHandler](../reference\live\httpclient\httpclient\functions/hcaddwebsocketroutedhandler.md) | Adds a callback to be invoked on websocket traffic in order to debug or trace the traffic. |  
| [HCCleanup](../reference\live\httpclient\httpclient\functions/hccleanup.md) | Immediately reclaims all resources associated with the library. If you called HCMemSetFunctions(), call this before shutting down your app's memory manager. |  
| [HCCleanupAsync](../reference\live\httpclient\httpclient\functions/hccleanup.md) | Reclaims all resources associated with the library. If you called HCMemSetFunctions(), call this before shutting down your app's memory manager. |  
| [HCGetLibVersion](../reference\live\httpclient\httpclient\functions/hcgetlibversion.md) | Returns the version of the library. |  
| [HCGetWebSocketConnectResult](../reference\live\httpclient\httpclient\functions/hcgetwebsocketconnectresult.md) | Gets the result for HCGetWebSocketConnectResult. |  
| [HCGetWebSocketSendMessageResult](../reference\live\httpclient\httpclient\functions/hcgetwebsocketsendmessageresult.md) | Gets the result from HCWebSocketSendMessage. |  
| [HCHttpCallCloseHandle](../reference\live\httpclient\httpclient\functions/hchttpcallclosehandle.md) | Decrements the reference count on the call object. |  
| [HCHttpCallCreate](../reference\live\httpclient\httpclient\functions/hchttpcallcreate.md) | Creates an HTTP call handle. |  
| [HCHttpCallDuplicateHandle](../reference\live\httpclient\httpclient\functions/hchttpcallduplicatehandle.md) | Duplicates the HCCallHandle object. |  
| [HCHttpCallGetId](../reference\live\httpclient\httpclient\functions/hchttpcallgetid.md) | Returns a unique uint64_t which identifies this HTTP call object. |  
| [HCHttpCallGetRequestUrl](../reference\live\httpclient\httpclient\functions/hchttpcallgetrequesturl.md) | Gets the request url for the HTTP call. |  
| [HCHttpCallPerformAsync](../reference\live\httpclient\httpclient\functions/hchttpcallperformasync.md) | Perform HTTP call using the HCCallHandle. |  
| [HCHttpCallRequestEnableGzipCompression](../reference\live\httpclient\httpclient\functions/hchttpcallrequestenablegzipcompression.md) | Enable GZIP compression on the provided body payload. |  
| [HCHttpCallRequestSetHeader](../reference\live\httpclient\httpclient\functions/hchttpcallrequestsetheader.md) | Set a request header for the HTTP call. |  
| [HCHttpCallRequestSetRequestBodyBytes](../reference\live\httpclient\httpclient\functions/hchttpcallrequestsetrequestbodybytes.md) | Set the request body bytes of the HTTP call. This API operation is mutually exclusive with HCHttpCallRequestSetRequestBodyReadFunction and will result in any custom read callbacks that were previously set on this call handle to be ignored. |  
| [HCHttpCallRequestSetRequestBodyReadFunction](../reference\live\httpclient\httpclient\functions/hchttpcallrequestsetrequestbodyreadfunction.md) | Sets a custom callback function that will be used to read the request body when the HTTP call is performed. If a custom read callback is used, any request body data previously set by HCHttpCallRequestSetRequestBodyBytes or HCHttpCallRequestSetRequestBodyString is ignored making these API operations mutually exclusive. |  
| [HCHttpCallRequestSetRequestBodyString](../reference\live\httpclient\httpclient\functions/hchttpcallrequestsetrequestbodystring.md) | Set the request body string of the HTTP call. This API operation is mutually exclusive with HCHttpCallRequestSetRequestBodyReadFunction and will result in any custom read callbacks that were previously set on this call handle to be ignored. |  
| [HCHttpCallRequestSetRetryAllowed](../reference\live\httpclient\httpclient\functions/hchttpcallrequestsetretryallowed.md) | Sets if retry is allowed for this HTTP call. |  
| [HCHttpCallRequestSetRetryCacheId](../reference\live\httpclient\httpclient\functions/hchttpcallrequestsetretrycacheid.md) | ID number of this REST endpoint used to cache the Retry-After header for fast fail. |  
| [HCHttpCallRequestSetRetryDelay](../reference\live\httpclient\httpclient\functions/hchttpcallrequestsetretrydelay.md) | Sets the HTTP retry delay in seconds. The default and minimum delay is 2 seconds. |  
| [HCHttpCallRequestSetSSLValidation](../reference\live\httpclient\httpclient\functions/hchttpcallrequestsetsslvalidation.md) | Enables or disables SSL server certificate validation for this specific HTTP call. |  
| [HCHttpCallRequestSetTimeout](../reference\live\httpclient\httpclient\functions/hchttpcallrequestsettimeoutwindow.md) | Sets the timeout for this HTTP call. |  
| [HCHttpCallRequestSetTimeoutWindow](../reference\live\httpclient\httpclient\functions/hchttpcallrequestsettimeoutwindow.md) | Sets the HTTP timeout window in seconds. |  
| [HCHttpCallRequestSetUrl](../reference\live\httpclient\httpclient\functions/hchttpcallrequestseturl.md) | Sets the url and method for the HTTP call. |  
| [HCHttpCallResponseGetHeader](../reference\live\httpclient\httpclient\functions/hchttpcallresponsegetheaderatindex.md) | Get a response header for the HTTP call for a given header name. |  
| [HCHttpCallResponseGetHeaderAtIndex](../reference\live\httpclient\httpclient\functions/hchttpcallresponsegetheaderatindex.md) | Gets the response headers at specific zero based index in the HTTP call. |  
| [HCHttpCallResponseGetNetworkErrorCode](../reference\live\httpclient\httpclient\functions/hchttpcallresponsegetnetworkerrorcode.md) | Get the network error code of the HTTP call. |  
| [HCHttpCallResponseGetNumHeaders](../reference\live\httpclient\httpclient\functions/hchttpcallresponsegetnumheaders.md) | Gets the number of response headers in the HTTP call. |  
| [HCHttpCallResponseGetPlatformNetworkErrorMessage](../reference\live\httpclient\httpclient\functions/hchttpcallresponsegetplatformnetworkerrormessage.md) | Get the platform network error message of the HTTP call. |  
| [HCHttpCallResponseGetResponseBodyBytes](../reference\live\httpclient\httpclient\functions/hchttpcallresponsegetresponsebodybytessize.md) | Get the response body buffer of the HTTP call. This API operation will fail if a custom write callback was set on this call handle using HCHttpCallResponseSetResponseBodyWriteFunction. |  
| [HCHttpCallResponseGetResponseBodyBytesSize](../reference\live\httpclient\httpclient\functions/hchttpcallresponsegetresponsebodybytessize.md) | Get the response body buffer size of the HTTP call. This API operation will fail if a custom write callback was set on this call handle using HCHttpCallResponseSetResponseBodyWriteFunction. |  
| [HCHttpCallResponseGetResponseString](../reference\live\httpclient\httpclient\functions/hchttpcallresponsegetresponsestring.md) | Get the response body string of the HTTP call. This API operation will fail if a custom write callback was set on this call handle using HCHttpCallResponseSetResponseBodyWriteFunction. |  
| [HCHttpCallResponseGetStatusCode](../reference\live\httpclient\httpclient\functions/hchttpcallresponsegetstatuscode.md) | Get the HTTP status code of the HTTP call response. |  
| [HCHttpCallResponseSetGzipCompressed](../reference\live\httpclient\httpclient\functions/hchttpcallresponsesetgzipcompressed.md) | Enable GZIP compression on the expected response. |  
| [HCHttpCallResponseSetResponseBodyWriteFunction](../reference\live\httpclient\httpclient\functions/hchttpcallresponsesetresponsebodywritefunction.md) | Sets a custom callback function that will be used to write the response body when the HTTP call is performed. Using a custom write callback will cause subsequent calls to HCHttpCallResponseGetResponseBodyBytesSize, HCHttpCallResponseGetResponseBodyBytes, and HCHttpCallGetResponseBodyString to fail as these are mutually exclusive. |  
| [HCHttpCallSetTracing](../reference\live\httpclient\httpclient\functions/hchttpcallsettracing.md) | Enables or disables tracing for this specific HTTP call. |  
| [HCHttpDisableAssertsForSSLValidationInDevSandboxes](../reference\live\httpclient\httpclient\functions/hchttpdisableassertsforsslvalidationindevsandboxes.md) | Disables asserts for SSL validation in console dev sandboxes. |  
| [HCInitialize](../reference\live\httpclient\httpclient\functions/hcinitialize.md) | Initializes the library instance. |  
| [HCIsInitialized](../reference\live\httpclient\httpclient\functions/hcisinitialized.md) | Returns true if library has been initialized by HCInitialize |  
| [HCMemGetFunctions](../reference\live\httpclient\httpclient\functions/hcmemgetfunctions.md) | Gets the memory hook functions to allow callers to control route memory allocations to their own memory manager. |  
| [HCMemSetFunctions](../reference\live\httpclient\httpclient\functions/hcmemsetfunctions.md) | Optionally sets the memory hook functions to allow callers to control route memory allocations to their own memory manager. |  
| [HCRemoveCallRoutedHandler](../reference\live\httpclient\httpclient\functions/hcremovecallroutedhandler.md) | Removes a previously added HCCallRoutedHandler. |  
| [HCRemoveWebSocketRoutedHandler](../reference\live\httpclient\httpclient\functions/hcremovewebsocketroutedhandler.md) | Removes a previously added HCWebSocketRoutedHandler. |  
| [HCSetGlobalProxy](../reference\live\httpclient\httpclient\functions/hcsetglobalproxy.md) | Manually sets an explicit proxy address. |  
| [HCWebSocketCloseHandle](../reference\live\httpclient\httpclient\functions/hcwebsocketclosehandle.md) | Decrements the reference count on the WebSocket object. |  
| [HCWebSocketConnectAsync](../reference\live\httpclient\httpclient\functions/hcwebsocketconnectasync.md) | Connects to the WebSocket. |  
| [HCWebSocketCreate](../reference\live\httpclient\httpclient\functions/hcwebsocketcreate.md) | Creates an WebSocket handle. |  
| [HCWebSocketDisconnect](../reference\live\httpclient\httpclient\functions/hcwebsocketdisconnect.md) | Disconnects / closes the WebSocket. |  
| [HCWebSocketDuplicateHandle](../reference\live\httpclient\httpclient\functions/hcwebsocketduplicatehandle.md) | Increments the reference count on the call object. |  
| [HCWebSocketGetBinaryMessageFragmentEventFunction](../reference\live\httpclient\httpclient\functions/hcwebsocketgetbinarymessagefragmenteventfunction.md) | Gets the WebSocket binary message fragment handler. |  
| [HCWebSocketGetEventFunctions](../reference\live\httpclient\httpclient\functions/hcwebsocketgeteventfunctions.md) | Gets the WebSocket functions to allow callers to respond to incoming messages and WebSocket close events. |  
| [HCWebSocketSendBinaryMessageAsync](../reference\live\httpclient\httpclient\functions/hcwebsocketsendbinarymessageasync.md) | Send binary message to the WebSocket. |  
| [HCWebSocketSendMessageAsync](../reference\live\httpclient\httpclient\functions/hcwebsocketsendmessageasync.md) | Send message the WebSocket |  
| [HCWebSocketSetBinaryMessageFragmentEventFunction](../reference\live\httpclient\httpclient\functions/hcwebsocketsetbinarymessagefragmenteventfunction.md) | Set the binary message fragment handler. The client functionContext passed to HCWebSocketCreate will also be passed to this handler. |  
| [HCWebSocketSetHeader](../reference\live\httpclient\httpclient\functions/hcwebsocketsetheader.md) | Set a header for the WebSocket. |  
| [HCWebSocketSetMaxReceiveBufferSize](../reference\live\httpclient\httpclient\functions/hcwebsocketsetmaxreceivebuffersize.md) | Configures how large the WebSocket receive buffer is allowed to grow before passing messages to clients. If a single message exceeds the maximum buffer size, the message will be broken down and passed to clients via multiple calls to the HCWebSocketMessageFunction. The default value is 20kb. |  
| [HCWebSocketSetProxyDecryptsHttps](../reference\live\httpclient\httpclient\functions/hcwebsocketsetproxydecryptshttps.md) | Allows proxy server to decrypt and inspect traffic; should be used only for debugging purposes This must be called after calling HCWebSocketSetProxyUri. Only applies to Win32 non-GDK builds |  
| [HCWebSocketSetProxyUri](../reference\live\httpclient\httpclient\functions/hcwebsocketsetproxyuri.md) | Set the proxy URI for the WebSocket. |  
  
## Structures  

| Structure | Description |  
| --- | --- |  
| [WebSocketCompletionResult](../reference\live\httpclient\httpclient\structs/websocketcompletionresult.md) | Used by HCWebSocketConnectAsync() and HCWebSocketSendMessageAsync(). |  
  
## Enumerations  

| Enumeration | Description |  
| --- | --- |  
| [HCCompressionLevel](../reference\live\httpclient\httpclient\enums/hccompressionlevel.md) | Defines the compression level that will be used on the compression algorithm. Lower levels perform less compression but have the highest speed in the compression and higher levels perform better compression but have the slowest speed in the compression.|  
| [HCConfigSetting](../reference\live\httpclient\httpclient\enums/hcconfigsetting.md) | Defines the config settings value that is passed to the below API's.|  




