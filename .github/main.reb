Rebol [
	purpose: "Specification for the Rebol-Triangulate CI workflow"
]

name: "Rebol-Triangulate CI"
nest: %Rebol-Triangulate.nest
on: [
	push pull_request [branches: [main]]
]
jobs: [
	windows [arch: [x64 x86 arm64]]
	linux   [arch: [x64 x86]]
	macos   [arch: [x64 arm64] if-rule: manual]
]
steps: [
	install "32bit gcc" [gcc-multilib g++-multilib] only linux
	build  "Rebol/Triangulate extension @ARCH@" %triangulate-@ARCH@.rebx %triangulate-@OS@-@ARCH@.rebx
	test   %ci-test.r3 skip [windows-arm64 linux-x86]
	upload %*.rebx*
]
