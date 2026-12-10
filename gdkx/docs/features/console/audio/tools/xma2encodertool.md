---
author: M-Stahl
title: "XMA2 encoder tool overview"
description: "Describes how this tool converts a set of PCM files to XMA2 format or an XMA2 file to PCM format."
ms.assetid: 7493def8-eb05-1e9a-e9dc-f7c9e4a32c4f
kindex: XMA2 encoder tool
ms.author: algren
ms.topic: article
edited: 07/11/2020
ms.date: '08/01/2022'
permissioned-type: private
---

# XMA2 encoder tool
   
  
The XMA2 command-line encoder tool (XMA2Encode) converts a set of Pulse Code Modulation (PCM) files to XMA2 format or an XMA2 file to PCM format.  
   
  
This tool can be used for both Xbox&nbsp;360 and Xbox One. For Xbox&nbsp;360, you can use the output of the tool without any changes. For Xbox One, the `seek` table might need to be byte swapped. The code to do this is in the [Xbox One format](#ID4E2DAC) section of this topic.   
   
   *  [Using XMA2Encode](#ID4E1)  
   *  [Xbox One format](#ID4E2DAC)  
   *  [Writing your own XMA encoder tool](#ID4EPEAC)  

 
<a id="ID4E1"></a>

   

## Using XMA2Encode  

The following code and table describe how to use XMA2Encode.

<table>
<tr><td>
<code>XMA2Encode file [/TargetFile xmafile][/PCMOutputFile pcmfile][/DecodeToPCM pcmfile][/BlockSize][/Quality value][/FilterHighFrequencies][/LoopWholeFile][/UseLoopPoints][/Speaker pos][/MeasureTime][/Verbose][/Help]</code>




</td></tr>
</table>




<table>
<tr><th>

Option</th><th>

Description</th></tr>

<tr><td><code>file</code></td><td> Specifies the file name of the file to convert. You can specify multiple file/speaker position pairs: <code>XMA2ENCODE pcmfile [/Speaker pos ...] [pcmfile [/Speaker pos ...] ...] [options]</code>.  
When you encode multiple files, XMA2Encode requires that the input files are either all single channel or all stereo with the last stream being mono or stereo, depending on the number of channels being encoded. 
<table>


<tr><td><b>NOTE:</b> XMA2Encode supports audio files in PCM format or the XMA2 format (with <code>/DecodeToPCM)</code> only.</td></tr>
</table>

 </td></tr>

<tr><td><code>/TargetFile xmafile</code></td><td> Encodes to &lt;<code>xmafile</code>> (only one target file is allowed). </td></tr>

<tr><td><code>/PCMOutputFile pcmfile</code></td><td> Decodes the generated XMA2 file back to &lt;<code>pcmfile</code>>. When you use this option, the tool generates two output files&mdash;an XMA2 encoded audio file and a PCM file, which is the result of decoding the XMA2 file that was just created. The resulting PCM file has the same audio quality as the new XMA2 file. You can preview the XMA2 file's quality on Windows. </td></tr>

<tr><td><code>/DecodeToPCM pcmfile</code></td><td> Decodes an existing XMA2 file to &lt;<code>pcmfile</code>>. </td></tr>

<tr><td><code>/BlockSize</code></td><td> Specifies the XMA2 compression block size to use (2 KB to 8,190 KB). The default block size is 64 KB. </td></tr>

<tr><td><code>/Quality value</code></td><td> Specifies the XMA2 compression quality level to use (1 to 100). The default value for quality is 60. </td></tr>

<tr><td><code>/FilterHighFrequencies</code></td><td> Filters out high frequencies in the source file. </td></tr>

<tr><td><code>/LoopWholeFile</code></td><td> Loops the entire file, even if loop points are already present. <code>LoopWholeFile</code> and <code>UseLoopPoints</code> are mutually exclusive. If neither the <code>LoopWholeFile</code> nor the <code>UseLoopPoints</code> argument is specified, the file doesn't loop, even if loop points are present. </td></tr>

<tr><td><code>/UseLoopPoints</code></td><td> Uses existing loop points, if present; otherwise, it doesn't loop. <code>LoopWholeFile</code> and <code>UseLoopPoints</code> are mutually exclusive. If neither the <code>LoopWholeFile</code> nor the <code>UseLoopPoints</code> argument is specified, the file doesn't loop, even if loop points are present. </td></tr>

<tr><td><code>/Speaker pos</code></td><td> Specifies the speaker assignment for a channel of the source file. This option must immediately follow the file name. &lt;<code>pos</code>> can be <code>[L &#124; R &#124; C &#124; LFE &#124; LS &#124; RS &#124; LB &#124; RB]</code>, where: <code>L</code> = Front left, <code>R</code> = Front right, <code>C</code> = Front center, <code>LFE</code> = Low frequency, <code>LS</code> = Left surround, <code>RS</code> = Right surround, <code>LB</code> = Left back, and <code>RB</code> = Right back.  
<table>


<tr><td><b>NOTE:</b> If an input file doesn't have a channel mask, or if it has a channel mask with a number of bits set that doesn't match the file's channel count and no speaker assignments are specified with the <code>Speaker</code> option, the resulting XMA file has a channel mask of 0. </td></tr>
</table>

 </td></tr>

<tr><td><code>/MeasureTime</code></td><td> Shows the time spent encoding. </td></tr>

<tr><td><code>/Verbose</code></td><td> Enables verbose output. </td></tr>

<tr><td><code>/Help</code></td><td> Shows this usage information. </td></tr>
</table>

 
<a id="remarks"></a>

   

### Remarks  
   
  
All options can be abbreviated to their first letters.
   
  
The following table lists the error codes that XMA2Encode can print to indicate problems with encoding.  
 
<table> 
<tr> <th>

Error Code</th> <th>

Description</th> </tr>
 
<tr> <td>0x88890001</td> <td>The specified loop points are invalid.</td> </tr>
 
<tr> <td>0x88890002</td> <td>The specified format is invalid.</td> </tr>
 
<tr> <td>0x88890003</td> <td>A parameter is out of range.</td> </tr>
 
<tr> <td>0x88890004</td> <td>A read operation failed.</td> </tr>
 
<tr> <td>0x88890005</td> <td>There was an invalid XMA frame.</td> </tr>
 
<tr> <td>0x88890006</td> <td>There was an incomplete XMA frame.</td> </tr>
 
<tr> <td>0x88890007</td> <td>The stuffing bit was zero.</td> </tr>
 
<tr> <td>0x88890008</td> <td>A data fetch failed.</td> </tr>
 </table>

   
<a id="ID4E2DAC"></a>

   

## Xbox One format  
   
  
The output of XMA2Encode must be `ULONG` byte-swapped for Xbox One. If the input is a .wav file, the output can be used without alteration.  
   
  
To byte-swap the `seek` table, use the following lines of code.  
   
```cpp
for(UINT32 i = 0;(i < xmaformat->BlockCount);i++)
    {
       rgpXMASeekTable[i] = _byteswap_ulong(rgpXMASeekTable[i]);
    }  
```
   
  
Consider adding the lines of code to your app to test the functionality, and then perhaps write a separate tool to perform the swap so that no preprocessing is required of your app.  
  
<a id="ID4EPEAC"></a>

   

## Writing your own XMA encoder tool  
   
  
It's possible to write your own encoder tool by using the methods defined in *xmaencoder.h* and implemented in *xmaencoder.lib*. The *xmaencoder.h* file is located by default in the *C:\Program Files (x86)\Microsoft GDK\191100\GXDK\toolKit\include* folder. The *xmaencoder.lib* file is located by default in the *C:\Program Files (x86)\Microsoft GDK\191100\GXDK\toolKit\lib\amd64* folder.   
   
  
The single method that's available in the header and library is [XAudio2XMAEncoder](./xma2encoder/methods/xaudio2xmaencoder-xmaencoder-xbox-microsoft-m.md).   
   
  
Don't use the `XMA2InMemoryEncoder` and `XMAInMemoryEncoder` methods (legacy) that are defined in the header.   
  
<a id="ID4EDFAC"></a>

   

## In this section  
  
[XMA2 encoder reference](./xma2encoder/atoc-xmaencoder.md)  
Describes the functions that are available in *xmaencoder.lib*.
 
<a id="ID4EJFAC"></a>

   

## See also  
 [XMA2 overview](../overviews/xma2-overview.md)

