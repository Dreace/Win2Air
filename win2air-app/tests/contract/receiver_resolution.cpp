#include <iostream>
#include <thread>

#include "../../src/Discovery/ProductNames.h"
#include "../../src/Discovery/ReceiverRegistry.h"
#include "../../src/Discovery/ReceiverResolver.h"
#include "test_support.h"
using namespace Win2Air;
void TestReceiverResolution() {
  struct OfficialName {
    char const* id;
    char const* en;
    char const* zh;
  };
  for (auto const& name : {
           OfficialName{"AudioAccessory5,1", "HomePod mini", "HomePod mini"},
           OfficialName{"AudioAccessorySingle5,1", "HomePod mini",
                        "HomePod mini"},
           OfficialName{"AudioAccessory11,1", "HomePod mini 2",
                        "HomePod mini 2"},
           OfficialName{"AudioAccessory1,1", "HomePod (1st generation)",
                        "HomePod（第 1 代）"},
           OfficialName{"AudioAccessory1,2", "HomePod (1st generation)",
                        "HomePod（第 1 代）"},
           OfficialName{"AudioAccessory6,1", "HomePod (2nd generation)",
                        "HomePod（第 2 代）"},
           OfficialName{"AppleTV5,3", "Apple TV HD", "Apple TV HD"},
           OfficialName{"AppleTV3,2", "Apple TV (3rd generation)",
                        "Apple TV（第 3 代）"},
           OfficialName{"AppleTV11,1", "Apple TV 4K (2nd generation)",
                        "Apple TV 4K（第 2 代）"},
           OfficialName{"AppleTV18,1", "Apple TV 4K (4th generation)",
                        "Apple TV 4K（第 4 代）"},
           OfficialName{"AirPort Express A1392",
                        "AirPort Express 802.11n (2nd Generation)",
                        "AirPort Express 802.11n（第 2 代）"},
           OfficialName{"HomeAccessory17,1", "Apple HomeView",
                        "Apple HomeView"},
           OfficialName{"HomeAccessory17,2", "Apple HomeView (Wall Mounted)",
                        "Apple HomeView (Wall Mounted)"},
           OfficialName{"RealityDevice14,1", "Apple Vision Pro (M2)",
                        "Apple Vision Pro (M2)"},
           OfficialName{"RealityDevice17,1", "Apple Vision Pro (M5)",
                        "Apple Vision Pro (M5)"},
           OfficialName{"Mac14,10", "MacBook Pro (16-inch, 2023)",
                        "MacBook Pro（16 英寸，2023 年）"},
           OfficialName{"Mac15,10", "MacBook Pro (14-inch, Nov 2023)",
                        "MacBook Pro（14 英寸，2023 年 11 月）"},
           OfficialName{"MacBookAir10,1", "MacBook Air (M1, 2020)",
                        "MacBook Air（M1，2020 年）"},
           OfficialName{"MacBookPro16,2",
                        "MacBook Pro (13-inch, 2020, Four Thunderbolt 3 ports)",
                        "MacBook Pro（13 英寸，2020 年，四个雷雳 3 端口）"},
           OfficialName{"iMac20,2", "iMac (Retina 5K, 27-inch, 2020)",
                        "iMac（视网膜 5K 显示屏，27 英寸，2020 年）"},
           OfficialName{"Mac15,4", "iMac (24-inch, 2023, Two ports)",
                        "iMac（24 英寸，2023 年，两个端口）"},
           OfficialName{"Mac13,1", "Mac Studio (2022)",
                        "Mac Studio（2022 年）"},
           OfficialName{"Mac16,10", "Mac mini (2024)", "Mac mini（2024 年）"},
           OfficialName{"Mac17,7", "MacBook Pro (14-inch, M5 Pro or M5 Max)",
                        "MacBook Pro（14 英寸，M5 Pro 或 M5 Max）"},
           OfficialName{"Mac17,5", "MacBook Neo", "MacBook Neo"},
           OfficialName{"MacBookPro15,1", "MacBook Pro", "MacBook Pro"},
           OfficialName{"MacBookPro15,2", "MacBook Pro", "MacBook Pro"},
           OfficialName{"Mac14,8", "Mac Pro", "Mac Pro"},
           OfficialName{"MacPro7,1", "Mac Pro", "Mac Pro"},
       }) {
    Require(ProductName(name.id, false) == name.en &&
                ProductName(name.id, true) == name.zh,
            (std::string("Apple receiver uses its official localized name: ") +
             name.id)
                .c_str());
  }
  Require(ProductName("", false, "Sonos").empty() &&
              ProductName("   ", false, "Sonos") == "   ",
          "Missing model identifiers never select a manufacturer product");
  Require(ProductName("AudioAccessory5,1", false).starts_with("HomePod mini") &&
              ProductName("MacBookPro18,1", false).find("MacBook Pro") !=
                  std::string::npos,
          "Embedded identities resolve speakers and Mac receivers without "
          "source catalogs");
  Require(ProductName("S39", false, "SONOS") == "Era 100" &&
              ProductName("S39", false, "Other") == "S39" &&
              ProductName("S39", false) == "S39",
          "Third party model labels require the advertised manufacturer");
  Require(
      ProductName("S39", false, " sonos ") == "Era 100" &&
          ProductName("Unknown receiver", true, "Sonos") == "Unknown receiver",
      "Manufacturer aliases retain exact model matching and unknown "
      "identifiers");
  struct ManufacturerName {
    char const* manufacturer;
    char const* id;
    char const* name;
  };
  for (auto const& product : {
           ManufacturerName{"NAD", "C658", "C 658"},
           ManufacturerName{"NAD", "CI720", "CI 720"},
           ManufacturerName{"NAD", "T758v3i", "T 758 V3i"},
           ManufacturerName{"NAD", "T777 V3", "T 777 V3"},
           ManufacturerName{"NAD", "M10", "M10"},
           ManufacturerName{"Bang & Olufsen", "Beoplay A9 (2nd gen.)",
                            "Beoplay A9 2nd Gen"},
           ManufacturerName{"B&O", "Beosound 1 (2nd gen.)",
                            "Beosound 1 2nd Gen"},
           ManufacturerName{"Naim", "Mu-so (2nd generation)",
                            "Mu-so 2nd Generation"},
           ManufacturerName{"Naim", "Mu-so Qb (2nd generation)",
                            "Mu-so Qb 2nd Generation"},
           ManufacturerName{"Tivoli Audio", "Model One Digital Gen 2",
                            "Model One Digital (Gen. 2)"},
           ManufacturerName{"Tivoli Audio", "Music System Home Gen 2",
                            "Music System Home (Gen. 2)"},
           ManufacturerName{"Sonos", "S13", "One (Gen 1)"},
           ManufacturerName{"Sonos", "S14", "Beam (Gen 1)"},
           ManufacturerName{"Sonos", "S33", "SYMFONISK Bookshelf (Gen 2)"},
           ManufacturerName{"Sony", "BRAVIA 7 (XR70)", "BRAVIA 7"},
           ManufacturerName{"Marantz", "AV 30", "AV 30"},
           ManufacturerName{"Marantz", "CINEMA 60 SERIES 2",
                            "CINEMA 60 SERIES 2"},
           ManufacturerName{"Roku", "Smart Soundbar (2020)",
                            "Roku Smart Soundbar"},
           ManufacturerName{"Roku", "Streambar (2020)", "Roku Streambar"},
           ManufacturerName{"Harman Kardon", "Citation One MKII",
                            "Citation ONE MKII"},
           ManufacturerName{"Belkin", "CONNECT Audio Adapter",
                            "SOUNDFORM CONNECT"},
           ManufacturerName{"SOUNDFORM", "ELITE Hi-Fi Smart Speaker",
                            "SOUNDFORM ELITE"},
           ManufacturerName{"Bose", "Portable Home Speaker",
                            "Portable Home Speaker"},
           ManufacturerName{"Yamaha", "XDA-QS5400RK", "XDA-QS5400RK"},
           ManufacturerName{"WiiM", "WiiM Pro Plus", "WiiM Pro Plus"},
       }) {
    Require(
        ProductName(product.id, false, product.manufacturer) == product.name &&
            ProductName(product.id, true, product.manufacturer) == product.name,
        (std::string("Manufacturer product names retain official spelling: ") +
         product.manufacturer + " / " + product.id)
            .c_str());
  }
  Require(ProductName("C658", true, "Other") == "C658" &&
              ProductName("Unlisted model", true, "NAD") == "Unlisted model",
          "Unverified receiver identities retain their advertised model text");
  std::map<std::string, ServiceAnnouncement> pending;
  for (unsigned i = 0; i < 1024; ++i)
    Require(EnqueueAnnouncement(pending, {std::to_string(i), false, 1}) ==
                (i < 256),
            "Discovery rejects excess new names before storing them");
  Require(pending.size() == 256 &&
              EnqueueAnnouncement(pending, {"0", false, 2}) &&
              pending.at("0").epoch == 2,
          "A full discovery queue still updates existing announcements");
  pending.erase("0");
  Require(EnqueueAnnouncement(pending, {"replacement", false, 3}) &&
              pending.size() == 256,
          "Discovery continues accepting new names after draining an item");
  ResolvedService service{"Living room._airplay._tcp.local",
                          "receiver.local",
                          7000,
                          9,
                          {{"deviceid", "aa:bb:cc:dd:ee:ff"},
                           {"model", "AudioAccessory"},
                           {"features", "0x200,0x10000"}},
                          {{"fe80::1", 9}}};
  service.txt["mf"] = "Apple";
  auto resolved = ReceiverFromService(service, 1);
  Require(resolved.record.manufacturer == "Apple",
          "Discovery retains the advertised manufacturer");
  Require(resolved.endpoint.scope_id == 9 &&
              resolved.record.features == ((uint64_t(1) << 48) | 512),
          "TXT and scoped numeric address stay associated");
  ReceiverRegistry registry;
  registry.Merge(resolved.record, resolved.endpoint);
  registry.Merge(resolved.record, resolved.endpoint);
  Require(registry.Records().size() == 1 &&
              registry.Records()[0].discovered_endpoints.size() == 1 &&
              !registry.Records()[0].identity_verified,
          "Duplicate announcements merge without granting authentication");
  resolved.endpoint.resolved_address = "fe80::2";
  registry.Merge(resolved.record, resolved.endpoint);
  Require(registry.Find(resolved.record.receiver_id)
                  .discovered_endpoints[0]
                  .resolved_address == "fe80::2",
          "New address replaces discovery endpoint without changing identity");
  auto other = resolved;
  other.record.receiver_id = "00:11:22:33:44:55";
  registry.Merge(other.record, other.endpoint);
  Require(registry.Records().size() == 2,
          "Equal receiver names preserve distinct identities");
  Require(KnownEndpoint(registry.Records(), "RECEIVER.LOCAL.", 7000)
                  ->resolved_address == "fe80::2",
          "Manual host prefers matching real DNS-SD endpoint with canonical "
          "hostname");
  Rejects([&] { KnownEndpoint(registry.Records(), "Living room", 7000); },
          "Duplicate display names require an unambiguous host or address");
  Rejects(
      [&] {
        registry.Authenticate(resolved.record.receiver_id,
                              other.record.receiver_id);
      },
      "Mismatched authenticated identity rejected");
  auto saved = resolved.record;
  saved.receiver_id = "aa:bb:cc:dd:ee:ff";
  saved.identity_verified = true;
  saved.volume = 0.4;
  ReceiverRegistry restored({saved});
  restored.Merge(resolved.record, resolved.endpoint);
  Require(KnownEndpoint(restored.Records(), "Living room", 7000)
                  ->resolved_address == "fe80::2",
          "Unique discovered name resolves to its actual endpoint before "
          "public probing");
  Require(restored.Records().size() == 1 &&
              restored.Find(resolved.record.receiver_id).volume == 0.4 &&
              restored.Find(resolved.record.receiver_id).receiver_id ==
                  saved.receiver_id,
          "Discovery preserves saved identity spelling and preferences across "
          "hexadecimal case differences");
  restored.Authenticate(saved.receiver_id, resolved.record.receiver_id);
  restored.RemoveEndpoint(resolved.record.receiver_id,
                          resolved.endpoint.resolved_address,
                          resolved.endpoint.port);
  Require(restored.Find(saved.receiver_id).discovered_endpoints.empty(),
          "Endpoint removal matches the stable identity across hexadecimal "
          "case differences");
  service.txt.erase("features");
  Require(!ReceiverFromService(service, 2).record.features,
          "Absent features remain unknown");
  service.port = 0;
  Rejects([&] { ReceiverFromService(service, 2); }, "Zero port rejected");
  Require(!ResolveHost("127.0.0.1", 7000, 1000, {}).empty(),
          "Native host resolution returns a numeric address");
  Rejects([&] { ResolveHost("127.0.0.1", 65536, 1000, {}); },
          "Port overflow rejected before socket conversion");
}
void DiscoverReceivers(wchar_t const *dll) {
  SenderLibrary library(dll);
  sender_runtime *runtime{};
  sender_error error{};
  sender_create_options options{
      SENDER_ABI_VERSION,
      sizeof(options),
      {1, "Win2Air discovery", "Win2Air", 4096, nullptr, nullptr, nullptr},
      {1000, 0},
      nullptr};
  Require(library.Create(options, &runtime, &error) == SENDER_OK,
          "Create native probe runtime");
  try {
    DnsSdBrowser browser;
    browser.Start(1);
    std::vector<std::string> seen;
    auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(8);
    while (std::chrono::steady_clock::now() < deadline) {
      for (auto const &event : browser.Take())
        if (!event.removed &&
            std::find(seen.begin(), seen.end(), event.instance) == seen.end()) {
          seen.push_back(event.instance);
          try {
            auto service = ResolveService(event.instance, 0, 2000, {});
            Require(!service.addresses.empty(),
                    "DNS-SD receiver supplies a numeric address");
            auto address = service.addresses.front().first;
            if (service.addresses.front().second)
              address += "%" + std::to_string(service.addresses.front().second);
            auto info =
                ProbeReceiver(library, runtime, address, service.port, 1, {});
            std::cout << info.record.name << " | " << info.record.model << " | "
                      << info.record.receiver_id << " | "
                      << info.endpoint.resolved_address << ":"
                      << info.endpoint.port << " | features="
                      << (info.record.features
                              ? std::to_string(*info.record.features)
                              : "unknown")
                      << "\n";
          } catch (std::exception const &failure) {
            std::cout << event.instance << " | unavailable: " << failure.what()
                      << "\n";
          }
        }
      std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    browser.Stop();
    Require(library.Destroy(runtime, &error) == SENDER_OK,
            "Release native probe runtime");
  } catch (...) {
    library.Destroy(runtime, &error);
    throw;
  }
}
