# Install script for directory: /mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/mnt/e/zhr/ClionProjects/hyperlog/third_party/protobuf/install")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "1")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set path to fallback-tool for dependency-resolution.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "cryptopp_dev" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE STATIC_LIBRARY FILES "/mnt/e/zhr/ClionProjects/hyperlog/third_party/protobuf/cryptopp/cryptopp/libcryptopp.a")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "cryptopp_dev" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/cryptopp" TYPE FILE FILES
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/3way.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/adler32.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/adv_simd.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/aes.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/aes_armv4.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/algebra.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/algparam.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/allocate.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/arc4.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/argnames.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/aria.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/arm_simd.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/asn.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/authenc.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/base32.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/base64.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/basecode.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/blake2.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/blowfish.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/blumshub.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/camellia.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/cast.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/cbcmac.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/ccm.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/chacha.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/chachapoly.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/cham.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/channels.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/cmac.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/config.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/config_align.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/config_asm.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/config_cpu.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/config_cxx.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/config_dll.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/config_int.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/config_misc.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/config_ns.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/config_os.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/config_ver.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/cpu.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/crc.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/cryptlib.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/darn.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/default.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/des.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/dh.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/dh2.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/dll.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/dmac.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/donna.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/donna_32.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/donna_64.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/donna_sse.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/drbg.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/dsa.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/eax.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/ec2n.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/eccrypto.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/ecp.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/ecpoint.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/elgamal.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/emsa2.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/eprecomp.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/esign.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/fhmqv.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/files.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/filters.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/fips140.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/fltrimpl.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/gcm.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/gf256.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/gf2_32.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/gf2n.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/gfpcrypt.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/gost.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/gzip.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/hashfwd.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/hc128.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/hc256.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/hex.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/hight.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/hkdf.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/hmac.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/hmqv.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/hrtimer.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/ida.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/idea.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/integer.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/iterhash.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/kalyna.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/keccak.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/lea.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/lsh.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/lubyrack.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/luc.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/mars.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/md2.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/md4.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/md5.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/mdc.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/mersenne.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/misc.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/modarith.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/modes.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/modexppc.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/mqueue.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/mqv.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/naclite.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/nbtheory.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/nr.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/oaep.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/oids.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/osrng.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/ossig.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/padlkrng.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/panama.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/pch.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/pkcspad.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/poly1305.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/polynomi.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/ppc_simd.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/pssr.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/pubkey.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/pwdbased.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/queue.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/rabbit.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/rabin.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/randpool.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/rc2.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/rc5.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/rc6.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/rdrand.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/rijndael.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/ripemd.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/rng.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/rsa.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/rw.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/safer.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/salsa.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/scrypt.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/seal.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/secblock.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/secblockfwd.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/seckey.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/seed.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/serpent.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/serpentp.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/sha.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/sha1_armv4.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/sha256_armv4.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/sha3.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/sha512_armv4.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/shacal2.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/shake.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/shark.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/simeck.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/simon.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/simple.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/siphash.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/skipjack.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/sm3.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/sm4.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/smartptr.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/sosemanuk.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/speck.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/square.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/stdcpp.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/strciphr.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/tea.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/threefish.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/tiger.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/trap.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/trunhash.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/ttmac.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/tweetnacl.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/twofish.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/vmac.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/wake.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/whrlpool.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/words.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/xed25519.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/xtr.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/xtrcrypt.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/xts.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/zdeflate.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/zinflate.h"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/zlib.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "cryptopp_dev" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/share/cmake/cryptopp/cryptopp-static-targets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/share/cmake/cryptopp/cryptopp-static-targets.cmake"
         "/mnt/e/zhr/ClionProjects/hyperlog/third_party/protobuf/cryptopp/cryptopp/CMakeFiles/Export/b2240bf58d48ab81379cb5dc4149e5db/cryptopp-static-targets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/share/cmake/cryptopp/cryptopp-static-targets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/share/cmake/cryptopp/cryptopp-static-targets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/cmake/cryptopp" TYPE FILE FILES "/mnt/e/zhr/ClionProjects/hyperlog/third_party/protobuf/cryptopp/cryptopp/CMakeFiles/Export/b2240bf58d48ab81379cb5dc4149e5db/cryptopp-static-targets.cmake")
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/cmake/cryptopp" TYPE FILE FILES "/mnt/e/zhr/ClionProjects/hyperlog/third_party/protobuf/cryptopp/cryptopp/CMakeFiles/Export/b2240bf58d48ab81379cb5dc4149e5db/cryptopp-static-targets-release.cmake")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "cryptopp_dev" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/cmake/cryptopp" TYPE FILE FILES
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/cryptopp/cryptopp/cryptoppConfig.cmake"
    "/mnt/e/zhr/ClionProjects/hyperlog/third_party/protobuf/cryptopp/cryptopp/cryptoppConfigVersion.cmake"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "cryptopp_dev" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/pkgconfig" TYPE FILE FILES "/mnt/e/zhr/ClionProjects/hyperlog/third_party/protobuf/cryptopp/cryptopp/cryptopp.pc")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/mnt/e/zhr/ClionProjects/hyperlog/third_party/protobuf/cryptopp/cryptopp/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
