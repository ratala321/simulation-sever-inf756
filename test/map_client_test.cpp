#include "map_client.h"

#include <gtest/gtest.h>

class MapClientTestSuite : public ::testing::Test {
};

TEST_F(MapClientTestSuite, GetAllMaps) {
	auto mapClient = SCS::MapClient{};

	mapClient.start("127.0.0.1", 5000);

	EXPECT_TRUE(mapClient.getAllMaps().has_value());
}
