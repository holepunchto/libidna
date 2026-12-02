#include <assert.h>
#include <idna.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <utf.h>
#include <utf/string.h>

// Converts `domain` and asserts that it comes out as `expected`.
static void
check(const char *domain, const char *expected) {
  utf8_string_t result;
  utf8_string_init(&result);

  int e = idna_url_to_unicode(
    utf8_string_view_init((const utf8_t *) domain, strlen(domain)),
    &result
  );

  printf("%s -> %.*s\n", domain, (int) result.len, result.data);

  assert(e == 0);
  assert(result.len == strlen(expected));
  assert(memcmp(result.data, expected, result.len) == 0);

  utf8_string_destroy(&result);
}

// Asserts that `domain` cannot be converted.
static void
check_invalid(const char *domain) {
  utf8_string_t result;
  utf8_string_init(&result);

  int e = idna_url_to_unicode(
    utf8_string_view_init((const utf8_t *) domain, strlen(domain)),
    &result
  );

  printf("%s -> rejected\n", domain);

  assert(e == -1);

  utf8_string_destroy(&result);
}

int
main() {
  // An ASCII domain is left as it stands.
  check("example.com", "example.com");
  check("", "");

  // A Punycode label is decoded.
  check("xn--bcher-kva.example", "bücher.example");
  check("xn--ls8h.xn--bcher-kva.example", "💩.bücher.example");

  // A domain is mapped and normalized as for ToASCII, so a domain converts the
  // same however it was written, including an uppercase prefix.
  check("BÜCHER.example", "bücher.example");
  check("XN--BCHER-KVA.example", "bücher.example");
  check("ex­ample.com", "example.com");

  // A Bidi domain name whose labels all satisfy the Bidi rule.
  check("xn--mgbh0fb.xn--kgbechtv", "مثال.إختبار");

  // A label that decodes to nothing but ASCII had no business being encoded.
  check_invalid("xn--a-ecp.example");

  // A label that decodes to a disallowed code point.
  check_invalid("xn--a.example");

  // A label that is not valid Punycode.
  check_invalid("xn--ls8.example");

  // A label of a Bidi domain name that breaks the Bidi rule, which is only
  // known once the domain as a whole has been decoded.
  check_invalid("1a.xn--mgbh0fb");
}
