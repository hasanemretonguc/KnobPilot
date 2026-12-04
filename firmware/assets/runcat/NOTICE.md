Cat frames `cat-0.png` … `cat-4.png` come from RunCat Neo
(https://github.com/runcat-dev/RunCatNeo, `LocalPackage/Sources/UserInterface/Resources/Media.xcassets/Runners/Cat`),
licensed under the Apache License 2.0 (see LICENSE in this folder). `tools/gen_runcat.py` converts them to
A8 frames in `firmware/main/cat_frames.c` (2x upscale, alpha x darkness); no other changes.
