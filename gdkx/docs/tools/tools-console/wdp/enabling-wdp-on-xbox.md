---
author: aablackm
title: "Enabling Xbox Device Portal"
description: "Describes how to enable or disable Xbox Device Portal on your Xbox One console."
ms.assetid: '0649bdc7-595d-8e78-7d4e-59fcd2c494e7'
kindex:
- Enabling Xbox Device Portal (Windows Device Portal on Xbox)
- WDP (Windows Device Portal on Xbox), enabling
- XDP (Xbox Device Portal), enabling
ms.author: bunmiogidan
ms.topic: article
edited: '09/23/2020'
ms.date: '08/01/2022'
permissioned-type: private
---

# Enabling Xbox Device Portal
   
  
To enable or disable Xbox Device Portal on your Xbox One console, select the **Remote Access Settings** button in the **Remote Access** tab on the **Home** screen in Developer Home (Dev Home) as shown in the following screenshots.  
  
 ![Screenshot of the Remote Access Settings button](xdp_1.png)  

 ![Screenshot of the Remote Access tab](xdp_2.png)  
  
When you connect to Xbox Device Portal from your web browser, a warning message appears (similar to the following screenshot) about the certificate that was provided. This is because the security certificate that was signed by your Xbox Development Kit isn't considered a well-known, trusted publisher. To access Xbox Device Portal, select **Continue to this webpage**.  

 ![Screenshot of the Continue to this webpage selection that's in a warning message about the provided certificate](xdp_3.png)  

<a id="use-a-custom-ssl-certificate"></a>  


## Use a custom SSL certificate  

To prevent this warning message from appearing when you connect to Xbox Device Portal, set your web browser to trust your dev kit. This is done by providing your own root certificate authority (*root CA*) and SSL certificate. The root CA signs the certificate to create a trusted connection. Each dev kit needs a unique certificate that's signed by the root CA. Use one root CA with multiple certificates to connect the same development PC to multiple dev kits. Use the same root CA on multiple development PCs to connect to the same dev kits by using the same certificates.  
  
### To provision Xbox Device Portal  
   
   1. If you or your organization has a root CA, use it to create certificates for each dev kit. 
   1. If you don't have a root CA, you must create your own. For instructions about how to do this and install your root CA to your development PC's Trusted Root Certification Authorities, see [Provision Device Portal with a custom SSL certificate](/windows/uwp/debug-test-perf/device-portal-ssl). <br/>  
   1. Create a signed certificate with the root CA for the dev kit. For information about how to do this, see the previous link. <br/>  
   1. Add the certificate to Xbox Device Portal by using the **Add Xbox Device Portal custom certificate** action in an unattended setup script.  <br/>  