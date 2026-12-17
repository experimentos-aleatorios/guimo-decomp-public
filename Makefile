.PHONY: all toolchain native-cc clean

all:
	bash build/build.sh

toolchain:
	bash build/fetch_toolchain.sh

native-cc:
	bash build/build_native_cc.sh

clean:
	rm -rf build/out
