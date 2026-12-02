add_fuzz_executables(
  url-to-ascii.c
  url-to-unicode.c
  PREFIX fuzz_
  DURATION 600
  LINK
    idna::static
)
