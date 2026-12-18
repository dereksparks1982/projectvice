// Optional development tool. The Linux build ships the resulting speech bank.
import {readFileSync,writeFileSync,mkdtempSync,unlinkSync,rmdirSync} from 'node:fs';
import {execFileSync} from 'node:child_process';
const input=readFileSync(new URL('../src/lines.inc',import.meta.url),'utf8').trim().split('\n');
const bytes=[Buffer.from("PVS1")];
const dir=mkdtempSync('/tmp/vice-voice-'),clip=dir+'/speech.txt';
try{for(const line of input){
 const [,voice,words]=line.match(/^LINE\(\w+,(\w+),"([^"]+)"\)$/);
 writeFileSync(clip,words);
 const pcm=execFileSync('ffmpeg',['-loglevel','error','-f','lavfi','-i',
   'flite=voice='+voice+':textfile='+clip,'-af','silenceremove=start_periods=1:start_threshold=-55dB:start_silence=0.04,volume=1.4',
   '-ar','11025','-ac','1','-f','s16le','pipe:1']);
 if(pcm.length<2000||pcm.length>280000)throw Error(words);
 const size=Buffer.alloc(4);size.writeUInt32LE(pcm.length/2);
 bytes.push(size,pcm);
}}finally{unlinkSync(clip);rmdirSync(dir);}
writeFileSync(new URL('../voices.pvs',import.meta.url),Buffer.concat(bytes));
console.log(input.length+' English clips');
