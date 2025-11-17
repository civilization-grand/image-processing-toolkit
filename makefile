
OBJECT_FILES = build/objects/main.o build/objects/BrightAdjust.o build/objects/PixelInvert.o build/objects/ThresholdImg.o

NASM_FLAGS = -f elf32
GCC_FLAGS = -m32 -c

build/program: $(OBJECT_FILES)
	gcc -m32 $(OBJECT_FILES) -o build/program

build/objects/main.o:
	gcc $(GCC_FLAGS) src/main.c -o build/objects/main.o

build/objects/BrightAdjust.o:
	nasm $(NASM_FLAGS) src/BrightAdjust.asm -o build/objects/BrightAdjust.o

build/objects/PixelInvert.o:
	nasm $(NASM_FLAGS) src/PixelInvert.asm -o build/objects/PixelInvert.o

build/objects/ThresholdImg.o:
	nasm $(NASM_FLAGS) src/ThresholdImg.asm -o build/objects/ThresholdImg.o


clean:
	rm -rf build/objects/*.o build/program