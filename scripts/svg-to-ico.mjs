import fs from 'node:fs';
import path from 'node:path';
import { Resvg } from '@resvg/resvg-js';

const [, , inputSvg, outputIco] = process.argv;
if (!inputSvg || !outputIco) {
  console.error('Usage: node svg-to-ico.mjs <input.svg> <output.ico>');
  process.exit(1);
}

const svgContent = fs.readFileSync(inputSvg, 'utf8');
// Include 20px and 24px for crisp 125%/150% DPI Windows tray rendering
const sizes = [16, 20, 24, 32, 48, 256];

const pngBuffers = sizes.map((size) => {
  const resvg = new Resvg(svgContent, {
    fitTo: { mode: 'width', value: size },
  });
  return resvg.render().asPng();
});

// Build standard Windows ICO header + directory entries (PNG-compressed images)
const count = sizes.length;
const headerSize = 6;
const entrySize = 16;
let offset = headerSize + count * entrySize;

const header = Buffer.alloc(headerSize);
header.writeUInt16LE(0, 0);     // Reserved
header.writeUInt16LE(1, 2);     // Type: 1 = ICO
header.writeUInt16LE(count, 4); // Image count

const entries = [];
for (let i = 0; i < count; i++) {
  const size = sizes[i];
  const png = pngBuffers[i];
  const entry = Buffer.alloc(entrySize);
  entry.writeUInt8(size === 256 ? 0 : size, 0); // Width (0 means 256)
  entry.writeUInt8(size === 256 ? 0 : size, 1); // Height (0 means 256)
  entry.writeUInt8(0, 2);                       // Color palette
  entry.writeUInt8(0, 3);                       // Reserved
  entry.writeUInt16LE(1, 4);                    // Color planes
  entry.writeUInt16LE(32, 6);                   // Bits per pixel
  entry.writeUInt32LE(png.length, 8);           // Image data size
  entry.writeUInt32LE(offset, 12);              // Offset in file
  entries.push(entry);
  offset += png.length;
}

fs.mkdirSync(path.dirname(outputIco), { recursive: true });
const icoBuffer = Buffer.concat([header, ...entries, ...pngBuffers]);
fs.writeFileSync(outputIco, icoBuffer);
console.log(`Generated ${outputIco} (${icoBuffer.length} bytes, sizes: ${sizes.join(', ')})`);
