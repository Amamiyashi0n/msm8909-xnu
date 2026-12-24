.PHONY: help doctor status build ios userland kernel pack pack-fast boot boot-fast verify cycle cycle3 clean deep-clean rescue-900e

help:
	@./xnu.sh help

doctor:
	@./xnu.sh doctor

status:
	@./xnu.sh status

build:
	@./xnu.sh build

ios:
	@./xnu.sh build --userland-only

userland:
	@./xnu.sh build --userland-only

kernel:
	@./xnu.sh build --kernel-only

pack:
	@./xnu.sh build --pack-only

pack-fast:
	@./xnu.sh build --pack-only --fast

boot:
	@./xnu.sh boot

boot-fast:
	@./xnu.sh boot-fast

verify:
	@./xnu.sh verify

cycle:
	@./xnu.sh cycle 1

cycle3:
	@./xnu.sh cycle 3

clean:
	@./xnu.sh clean

deep-clean:
	@./xnu.sh clean --deep

rescue-900e:
	@./xnu.sh rescue-900e
