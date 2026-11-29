// Usage: node dsk-to-woz.cjs [dos|prodos] source new-output.woz
// Without an explicit order, .do selects DOS and .po selects ProDOS.
const fs = require('node:fs');
const { crc32 } = require('node:zlib');
const order = {
  dos: [0,7,14,6,13,5,12,4,11,3,10,2,9,1,8,15],
  prodos: [0,8,1,9,2,10,3,11,4,12,5,13,6,14,7,15],
};
const gcr = Buffer.from('96979a9b9d9e9fa6a7abacadaeafb2b3b4b5b6b7b9babbbcbdbebfcbcdcecfd3d6d7d9dadbdcdddedfe5e6e7e9eaebecedeeeff2f3f4f5f6f7f9fafbfcfdfeff','hex');
const bin = b => b.toString(2).padStart(8, '0');
const sync = '1111111100';
function sector(track, id, data) {
  const bytes = [0xd5,0xaa,0x96];
  for (const v of [254,track,id,254^track^id]) bytes.push(0xaa|(v>>1),0xaa|v);
  bytes.push(0xde,0xaa,0xeb);
  const addr = bytes.map(bin).join('');
  const six = new Uint8Array(342);
  for (let i=0; i<256; ++i) {
    const v=data[i], pair=((v&1)<<1)|((v&2)>>1);
    six[i%86] |= pair << (2*Math.floor(i/86));
    six[86+i] = v>>2;
  }
  const field = [0xd5,0xaa,0xad];
  let prev=0;
  for (const v of six) { field.push(gcr[v^prev]); prev=v; }
  field.push(gcr[prev],0xde,0xaa,0xeb);
  return sync.repeat(20)+addr+sync.repeat(5)+field.map(bin).join('');
}
function encode(src, layout) {
  if (!Object.hasOwn(order,layout)) throw Error('Specify dos or prodos sector order');
  if (src.length !== 143360) throw Error('Expected a standard 143360-byte sector image');
  const blocks=13, out=Buffer.alloc(1536+35*blocks*512);
  Buffer.from('574f5a32ff0a0d0a','hex').copy(out);
  function chunk(at,id,len) { out.write(id,at); out.writeUInt32LE(len,at+4); }
  chunk(12,'INFO',60);
  out.set([2,1,1,0,1],20);
  out.write('Pocket DSK prototype'.padEnd(32),25);
  out[57]=1; out[59]=32; out[64]=blocks;
  chunk(80,'TMAP',160); out.fill(255,88,248);
  chunk(248,'TRKS',out.length-256);
  for(let t=0;t<35;t++) {
    out.fill(t,88+Math.max(0,4*t-1),88+4*t+2);
    let bits='';
    for(let s=0;s<16;s++) {
      const off=t*4096+order[layout][s]*256;
      bits+=sector(t,s,src.subarray(off,off+256));
    }
    // Circular sync gap: finish the revolution at the same phase as the reference.
    bits+=sync.slice(4)+sync.repeat(21)+sync.slice(0,8);
    if(bits.length!==50688) throw Error('Unexpected track length');
    const e=256+t*8, start=3+t*blocks;
    out.writeUInt16LE(start,e); out.writeUInt16LE(blocks,e+2);
    out.writeUInt32LE(bits.length,e+4);
    for(let i=0;i<bits.length;i+=8) out[start*512+i/8]=parseInt(bits.slice(i,i+8),2);
  }
  out.writeUInt32LE(crc32(out.subarray(12)),8);
  return out;
}
module.exports=encode;
if(require.main===module) {
  const args=process.argv.slice(2);
  if(args.length!==2 && args.length!==3) throw Error('Usage: node dsk-to-woz.cjs [dos|prodos] source new-output.woz');
  const [input,output]=args.slice(-2);
  const ext=require('node:path').extname(input).toLowerCase();
  const layout=args.length===3 ? args[0] : ext==='.do' ? 'dos' : ext==='.po' ? 'prodos' : undefined;
  if(!layout) throw Error('Sector order is ambiguous; specify dos or prodos');
  fs.writeFileSync(output,encode(fs.readFileSync(input),layout),{flag:'wx'});
}
