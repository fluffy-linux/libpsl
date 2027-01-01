# What needs libidn2, opened by libpsl at the first name that isn't ASCII.  In a
# directory of its own, so that the tests can do without it.
if enable_runtime == 'libidn2'
  shared_module('psl-idn', 'idn.c',
    dependencies : [libidn2_dep, libunistring],
    gnu_symbol_visibility: 'hidden',
    install: true)
endif
