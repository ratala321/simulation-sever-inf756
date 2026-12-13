#include "map_client.h"

#include <gtest/gtest.h>

class GameDataClientTestSuite : public ::testing::Test {
};

TEST_F(GameDataClientTestSuite, GetAllMaps) {
	auto mapClient = SCS::GameDataClient{ "127.0.0.1", 5000 };

	EXPECT_TRUE(mapClient.getData<SCS::SimMapBucket::GameDataContainer>("/").has_value());
}
