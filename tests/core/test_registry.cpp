#include <catch2/catch_test_macros.hpp>
#include <memory>
#include "nog/core/registry.hpp"

// does nothing, only there to be stored
struct FakeConverter : Converter
{
    ConvertResult convert(const std::filesystem::path &,
                          const std::filesystem::path &,
                          const ConvertOptions &) const override
    {
        return {};
    }
};

TEST_CASE("registry finds what was added")
{
    ConverterRegistry registry;
    auto fake = std::make_shared<FakeConverter>();

    REQUIRE(registry.add(Format::Png, Format::Jpeg, fake));
    REQUIRE(registry.find(Format::Png, Format::Jpeg) == fake.get());
}

TEST_CASE("registry returns nullptr for a missing pair")
{
    ConverterRegistry registry;
    registry.add(Format::Png, Format::Jpeg, std::make_shared<FakeConverter>());

    REQUIRE(registry.find(Format::Jpeg, Format::Png) == nullptr);
}

TEST_CASE("registry rejects the same pair twice")
{
    ConverterRegistry registry;
    auto first = std::make_shared<FakeConverter>();

    REQUIRE(registry.add(Format::Png, Format::Jpeg, first));
    REQUIRE_FALSE(registry.add(Format::Png, Format::Jpeg, std::make_shared<FakeConverter>()));
    REQUIRE(registry.find(Format::Png, Format::Jpeg) == first.get());
}