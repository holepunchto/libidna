#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <utf.h>
#include <utf/string.h>

#include <idna.h>

int
LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  utf8_string_view_t domain = utf8_string_view_init((const utf8_t *) data, size);

  utf8_string_t unicode, ascii;
  utf8_string_init(&unicode);
  utf8_string_init(&ascii);

  int err = idna_url_to_unicode(domain, &unicode);

  // A domain converts to Unicode exactly when it converts to ASCII.
  assert((err == 0) == (idna_url_to_ascii(domain, &ascii) == 0));

  if (err == 0) {
    // Converting the Unicode form to ASCII gives the same result as converting
    // the domain itself.
    utf8_string_t again;
    utf8_string_init(&again);

    err = idna_url_to_ascii(utf8_string_view(&unicode), &again);

    assert(err == 0);
    assert(utf8_string_compare(&again, &ascii) == 0);

    utf8_string_destroy(&again);
  }

  utf8_string_destroy(&unicode);
  utf8_string_destroy(&ascii);

  return 0;
}
