.PHONY: status build userland boot verify cycle cycle3 clean deep-clean rescue-900e

status:
	@./xnu.sh status

build:
	@./xnu.sh build

userland:
	@./xnu.sh build --userland-only

boot:
	@./xnu.sh boot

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
