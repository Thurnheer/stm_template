(use-modules (gnu packages embedded)
	     (gnu packages)
	     (guix profiles))

(concatenate-manifests
  (list
    (manifest
      (list
	  (package->manifest-entry
	     (make-arm-none-eabi-toolchain-12.3.rel1
	       ))))
(specifications->manifest
 '("python"
   "python-requests"
   "file"
   "cmake"
   "gcc-toolchain"
   "clang"
   "clang-toolchain"
   ;"clang-tools"
   "ninja"
   "gdb-multiarch"
   "gdb"
   "usbutils"
   "picocom"
   "stlink"
   "openocd"))))
