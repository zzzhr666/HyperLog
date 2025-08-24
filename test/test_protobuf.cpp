#include <gtest/gtest.h>
#include "internal_log.h"
#include "protobuf/effective_message.pb.h"
#include "crypto/crypto.h"
class testprotobuf: public testing::Test{
protected:
};


TEST_F(testprotobuf,testprotobuf){
    auto msg = new EffectiveMsg();
    msg->set_line(1);
    msg->set_level(2);
    std::string s = msg->SerializeAsString();
    LOG_INFO("serialized string: {}",logger::crypto::BinaryKeyToHex(s) );
    delete msg;
}