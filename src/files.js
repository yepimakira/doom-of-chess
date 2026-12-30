// a small disk for the engine, kept in memory: enough for saved games
function disk(files, memory, saved) {
  const open = new Map(); let next = 4;
  const view = () => new DataView(memory().buffer), bytes = () => new Uint8Array(memory().buffer);
  const path = (p, n) => new TextDecoder().decode(bytes().slice(p, p + n)).split('/').filter(s => s && s !== '.').join('/');
  const parts = (io, n) => Array.from({ length: n }, (_, i) => [view().getUint32(io + 8 * i, true), view().getUint32(io + 8 * i + 4, true)]);
  const stat = (at, size, dir) => { bytes().fill(0, at, at + 64); view().setUint8(at + 16, dir ? 3 : 4); view().setBigUint64(at + 32, BigInt(size), true); };
  const calls = {
    fd_prestat_get(fd, out) { if (fd !== 3) return 8; view().setUint32(out, 0, true); view().setUint32(out + 4, 1, true); return 0; },
    fd_prestat_dir_name(fd, p) { bytes()[p] = 47; return 0; },
    fd_fdstat_get(fd, out) { bytes().fill(0, out, out + 24); view().setUint8(out, fd === 3 ? 3 : fd < 3 ? 2 : 4); view().setBigUint64(out + 8, ~0n & 0xffffffffffffffffn, true); view().setBigUint64(out + 16, 0xffffffffffffffffn, true); return 0; },
    fd_fdstat_set_flags() { return 0; },
    path_open(fd, look, p, n, flags, a, b, c, out) {
      const name = path(p, n);
      if (flags & 1 && !files.has(name) || flags & 8 && files.has(name)) files.set(name, new Uint8Array(0));
      if (!files.has(name)) return 44;
      open.set(next, { name, at: 0, wrote: false }); view().setUint32(out, next++, true); return 0;
    },
    fd_read(fd, io, n, out) {
      const f = open.get(fd); if (!f) return 8; let got = 0;
      for (const [p, l] of parts(io, n)) { const d = files.get(f.name).subarray(f.at, f.at + l); bytes().set(d, p); f.at += d.length; got += d.length; }
      view().setUint32(out, got, true); return 0;
    },
    fd_write(fd, io, n, out) {
      const f = open.get(fd); let put = 0;
      for (const [p, l] of parts(io, n)) {
        if (f) {
          let d = files.get(f.name);
          if (f.at + l > d.length) { const g = new Uint8Array(f.at + l); g.set(d); files.set(f.name, d = g); }
          d.set(bytes().subarray(p, p + l), f.at); f.at += l; f.wrote = true;
        }
        put += l;
      }
      view().setUint32(out, put, true); return 0;
    },
    fd_seek(fd, by, from, out) {
      const f = open.get(fd); if (!f) return 70;
      f.at = Number(by) + (from === 0 ? 0 : from === 1 ? f.at : files.get(f.name).length); view().setBigUint64(out, BigInt(f.at), true); return 0;
    },
    fd_close(fd) { open.delete(fd); return 0; },
    fd_filestat_get(fd, out) { const f = open.get(fd); stat(out, f ? files.get(f.name).length : 0, fd === 3); return 0; },
    path_filestat_get(fd, look, p, n, out) { const d = files.get(path(p, n)); if (!d) return 44; stat(out, d.length, false); return 0; },
    path_create_directory() { return 0; },
    path_unlink_file(fd, p, n) { return files.delete(path(p, n)) ? 0 : 44; },
    path_rename(fd, p, n, fd2, q, m) { const a = path(p, n), b = path(q, m); if (!files.has(a)) return 44; files.set(b, files.get(a)); files.delete(a); saved(b, files.get(b)); return 0; },
    environ_get() { return 0; },
    environ_sizes_get(a, b) { view().setUint32(a, 0, true); view().setUint32(b, 0, true); return 0; },
    proc_exit() { throw new Error('the engine stopped'); }
  };
  return new Proxy(calls, { get: (o, k) => o[k] || (() => 52) });
}
