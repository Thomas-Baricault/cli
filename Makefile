INSTALL_PREFIX	?=	


all: build

configure:
	@cmake -S . -B build -DCMAKE_INSTALL_PREFIX="$(INSTALL_PREFIX)"

build: configure
	@cmake --build build --parallel

clean:
	@rm -dfr build

re: clean build

install: build
	@cmake --install build
	@cmake -P cmake/generate_uninstall.cmake

uninstall:
	@if [ -f uninstall.cmake ]; then	\
		cmake -P uninstall.cmake;		\
		rm -f uninstall.cmake;			\
	fi

reinstall: uninstall install


.PHONY: all configure build clean re install uninstall reinstall
