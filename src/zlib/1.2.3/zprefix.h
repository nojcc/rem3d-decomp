/* Not part of zlib. The executable's second copy has other names for everything it exports: they sort as if a prefix
   were in front of them, but the executable does not hold it. unk_ stands in for it. */
#ifndef ZPREFIX_H
#define ZPREFIX_H

#define adler32                unk_adler32
#define adler32_combine        unk_adler32_combine
#define crc32                  unk_crc32
#define crc32_combine          unk_crc32_combine
#define get_crc_table          unk_get_crc_table
#define deflate                unk_deflate
#define deflateBound           unk_deflateBound
#define deflateCopy            unk_deflateCopy
#define deflateEnd             unk_deflateEnd
#define deflateInit_           unk_deflateInit_
#define deflateInit2_          unk_deflateInit2_
#define deflateParams          unk_deflateParams
#define deflatePrime           unk_deflatePrime
#define deflateReset           unk_deflateReset
#define deflateSetDictionary   unk_deflateSetDictionary
#define deflateSetHeader       unk_deflateSetHeader
#define deflateTune            unk_deflateTune
#define deflate_copyright      unk_deflate_copyright
#define inflate                unk_inflate
#define inflateCopy            unk_inflateCopy
#define inflateEnd             unk_inflateEnd
#define inflateGetHeader       unk_inflateGetHeader
#define inflateInit_           unk_inflateInit_
#define inflateInit2_          unk_inflateInit2_
#define inflatePrime           unk_inflatePrime
#define inflateReset           unk_inflateReset
#define inflateSetDictionary   unk_inflateSetDictionary
#define inflateSync            unk_inflateSync
#define inflateSyncPoint       unk_inflateSyncPoint
#define inflate_copyright      unk_inflate_copyright
#define inflate_fast           unk_inflate_fast
#define inflate_table          unk_inflate_table
#define zError                 unk_zError
#define zcalloc                unk_zcalloc
#define zcfree                 unk_zcfree
#define zlibCompileFlags       unk_zlibCompileFlags
#define zlibVersion            unk_zlibVersion
#define z_errmsg               unk_z_errmsg
#define _dist_code             unk__dist_code
#define _length_code           unk__length_code
#define _tr_align              unk__tr_align
#define _tr_flush_block        unk__tr_flush_block
#define _tr_init               unk__tr_init
#define _tr_stored_block       unk__tr_stored_block
#define _tr_tally              unk__tr_tally

#endif
