// The IN6_IS_ADDR_ tests, each against addresses in and just outside its range (RFC 4291 §2.4-2.7,
// RFC 3493 §6.4): :: is unspecified alone, ::1 the loopback, ff00::/8 multicast with its scope in the
// low four bits of the second byte, fe80::/10 link-local and fec0::/10 site-local, ::ffff:0:0/96
// IPv4-mapped, ::/96 IPv4-compatible but for :: and ::1. Each test reads its argument once.
#include "test.h"
#include "posix_prelude.h"
#include <arpa/inet.h>
static struct in6_addr a;
static void is(const char *s) {
    inet_pton(AF_INET6, s, &a);
    pd(IN6_IS_ADDR_UNSPECIFIED(&a)); pd(IN6_IS_ADDR_LOOPBACK(&a)); pd(IN6_IS_ADDR_MULTICAST(&a)); pd(IN6_IS_ADDR_LINKLOCAL(&a));
    pd(IN6_IS_ADDR_SITELOCAL(&a)); pd(IN6_IS_ADDR_V4MAPPED(&a)); pd(IN6_IS_ADDR_V4COMPAT(&a)); pd(IN6_IS_ADDR_MC_NODELOCAL(&a));
    pd(IN6_IS_ADDR_MC_LINKLOCAL(&a)); pd(IN6_IS_ADDR_MC_SITELOCAL(&a)); pd(IN6_IS_ADDR_MC_ORGLOCAL(&a)); pd(IN6_IS_ADDR_MC_GLOBAL(&a));
    ps(s); nl();
}
int main(void) {
    struct in6_addr list[2];
    int i = 0;
    is("::"); is("::1"); is("::2"); is("::0.0.1.0"); is("::1.2.3.4"); is("::ffff:1.2.3.4"); is("::1:ffff:1.2.3.4");
    is("fe80::1"); is("febf::1"); is("fec0::1"); is("feff::1"); is("fe7f::1"); is("ff01::1"); is("ff02::1"); is("ff05::1");
    is("ff08::1"); is("ff0e::1"); is("ff1e::1"); is("ff00::1"); is("fe00::");
    memset(list, 0, sizeof list); pd(IN6_IS_ADDR_UNSPECIFIED(&list[i++])); pd(i); nl();
    return 0;
}
