---
author: M-Stahl
title: "xWMA encoder tool overview"
description: "Describes how the encoder encodes a sound file in the xWMA format."
ms.assetid: 1246e55a-6c1d-3eb7-17cb-5a45279f392e
kindex:
- xWMA command-line encoder, xWMAEncode.exe
- encoder for sound files, xWMAEncode
- command-line encoder, xWMAEncode
- convert a sound file to xWMA format
- xWMAEncode.exe
ms.author: algren
ms.topic: article
edited: 07/11/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# xWMA command-line encoder
   
   *  [Using the xwmaencoder tool](#ID4E2)  
   *  [Writing your own xWMA encoder tool](#ID4EVH)  

 
<a id="ID4E2"></a>

   

## Using the xwmaencoder tool  
   
  
The xWMA command-line encoder tool (xwmaencoder) encodes a sound file in the xWMA format.  
 
The following code and table describe how to use xwmaencoder.

<table>
<tr><td><code>xWMAEncode [-b <i>N</i>] <i>Input File</i> <i>Output File</i></code>



</td></tr>
</table>



 
<table>
<tr><th>

Option</th><th>

Description</th></tr>

<tr><td><code>-b <i>N</i></code></td><td> Specifies the bit rate. The default bit rate is 48000. The following table shows the input formats allowed and the bit rates that you can specify for those formats. Bit rates in bold type are the actual bit rates that are available. Bit rates in regular type are provided as a convenience when you're batch processing audio files. They map to the closest bit rate that's available.  
<table> 
<tr> <th>

Input sample rate</th> <th>

Input channels</th> <th>

Allowed bit rates</th> </tr>
 
<tr> <td>22050</td> <td>Mono</td> <td> <b>20000</b>, 48000, 192000 </td> </tr>
 
<tr> <td>22050</td> <td>Stereo</td> <td> <b>32000</b>, 48000, 192000 </td> </tr>
 
<tr> <td>32000</td> <td>Mono</td> <td> <b>20000</b>, 48000, 192000 </td> </tr>
 
<tr> <td>32000</td> <td>Stereo</td> <td> <b>32000</b>, <b>48000</b>, 192000 </td> </tr>
 
<tr> <td>44100</td> <td>Mono</td> <td> <b>32000</b>, <b>48000</b>, 96000, 192000 </td> </tr>
 
<tr> <td>44100</td> <td>Stereo</td> <td> <b>32000</b>, <b>48000</b>, <b>96000</b>, <b>192000</b> </td> </tr>
 
<tr> <td>44100</td> <td>5.1</td> <td>48000, <b>96000 (maps to 128000)</b>, <b>192000</b> </td> </tr>
 
<tr> <td>48000</td> <td>Stereo</td> <td> <b>48000</b>, <b>64000</b>, <b>96000</b>, <b>160000</b>, <b>192000</b> </td> </tr>
 
<tr> <td>48000</td> <td>5.1</td> <td> <b>48000 (maps to 128000)</b>, <b>192000</b> </td> </tr>
 </table>

 Other combinations are supported by converting the source data to the nearest valid sample rate. The conversion has the following exceptions. <ul>
<li>A bit rate of 20000 can be specified only for mono files.<br/></li>
<li>A bit rate of 32000 can't be specified for 6-channel files.<br/></li>
<li>A bit rate of 64000 or 160000 can be specified only for stereo files.<br/></li>
<li>Conversions resulting in sample rates that are less than 50 percent or greater than 200 percent of the original sample rate produce a warning message.<br/></li>
</ul>
</td></tr>

<tr><td><code><i>Input File</i></code></td><td>The file name of the file to convert.
<table>


<tr><td><b>NOTE:</b> If the input is a .wav file, the output is xWMA. Otherwise, the input is treated as an xWMA file with the output being a .wav file. </td></tr>
</table>

</td></tr>

<tr><td><code><i>Output File</i></code></td><td>The file name of the converted file.</td></tr>
</table>


<a id="ID4EVH"></a>

  

## Writing your own xWMA encoder tool  
  
It's possible to write your own encoder tool by using the methods defined in *xwmaencoder.h* and implemented in *xwmaencoder.lib*. The *xwmaencoder.h* file is located by default in the *C:\Program Files (x86)\Microsoft GDK\191100\GXDK\toolKit\include* folder. The *xwmaencoder.lib* file is located by default in the *C:\Program Files (x86)\Microsoft GDK\191100\GXDK\toolKit\lib\amd64* folder.   
  
The single method that's available in the header and library is [XWMAEncoder](./xwmaencoder/methods/xwmaencoder-xwmaencoder-xbox-microsoft-m.md).   

<a id="ID4EDAAC"></a>


## In this section  
  
[xWMA encoder reference](./xwmaencoder/atoc-xwmaencoder.md)  
Describes the functions that are available in *xwmaencoder.lib*.

<a id="ID4EJAAC"></a>

  

## See also  
[xWMA overview](../overviews/xwma-overview.md)

