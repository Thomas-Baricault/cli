set(NAME "cli")
set(VERSION "1.0.0")

set(PACKAGES
    tbaricault_str
    tbaricault_uniconvert
)

set(TARGETS
    tbaricault::str
    tbaricault::uniconvert
)

set(SRC
    BaseArg
    Command
    Context
    Flag
    utils
)
