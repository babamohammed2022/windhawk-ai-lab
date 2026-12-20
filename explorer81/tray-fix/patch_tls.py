import sys, pefile, struct
def patch(path):
    pe = pefile.PE(path)
    tls_rva = pe.OPTIONAL_HEADER.DATA_DIRECTORY[9].VirtualAddress
    assert tls_rva, "no tls dir"
    exp = None
    for s in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        if s.name == b"Wrp81TlsCallbacks": exp = s.address
    assert exp, "export not found"
    va = pe.OPTIONAL_HEADER.ImageBase + exp
    off = pe.get_offset_from_rva(tls_rva)
    data = bytearray(open(path,'rb').read())
    before = struct.unpack_from('<Q', data, off+24)[0]
    struct.pack_into('<Q', data, off+24, va)
    open(path,'wb').write(data)
    print(f"{path}: tls_rva=0x{tls_rva:X} callbacks_rva=0x{exp:X} va=0x{va:X} (before 0x{before:X})")
for p in sys.argv[1:]: patch(p)
