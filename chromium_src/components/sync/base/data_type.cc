/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

// clang-format off
#define BRAVE_SPECIFICS_FIELD_NUMBER_TO_DATA_TYPE \
    {sync_pb::EntitySpecifics::kAiChatConversationFieldNumber, AI_CHAT_CONVERSATION},

#define BRAVE_ADD_DEFAULT_FIELD_VALUE \
    case AI_CHAT_CONVERSATION: specifics->mutable_ai_chat_conversation(); break;

#define BRAVE_GET_SPECIFICS_FIELD_NUMBER_FROM_DATA_TYPE \
    case AI_CHAT_CONVERSATION: return sync_pb::EntitySpecifics::kAiChatConversationFieldNumber;

#define BRAVE_DATA_TYPE_TO_DEBUG_STRING \
    case AI_CHAT_CONVERSATION: return "AI Chat Conversation";

#define BRAVE_DATA_TYPE_TO_HISTOGRAM_SUFFIX \
    case AI_CHAT_CONVERSATION: return "AI_CHAT_CONVERSATION";

#define BRAVE_DATA_TYPE_HISTOGRAM_VALUE \
    case AI_CHAT_CONVERSATION: return DataTypeForHistograms::kAIChatConversation;

#define BRAVE_DATA_TYPE_TO_STABLE_LOWER_CASE_STRING \
    case AI_CHAT_CONVERSATION: return "ai_chat_conversation";
// clang-format on

#define EncryptableUserTypes EncryptableUserTypes_ChromiumImpl
#include <components/sync/base/data_type.cc>
#undef EncryptableUserTypes
#undef BRAVE_DATA_TYPE_TO_STABLE_LOWER_CASE_STRING
#undef BRAVE_DATA_TYPE_HISTOGRAM_VALUE
#undef BRAVE_DATA_TYPE_TO_HISTOGRAM_SUFFIX
#undef BRAVE_DATA_TYPE_TO_DEBUG_STRING
#undef BRAVE_GET_SPECIFICS_FIELD_NUMBER_FROM_DATA_TYPE
#undef BRAVE_ADD_DEFAULT_FIELD_VALUE
#undef BRAVE_SPECIFICS_FIELD_NUMBER_TO_DATA_TYPE

namespace syncer {

DataTypeSet EncryptableUserTypes() {
  DataTypeSet encryptable_user_types = EncryptableUserTypes_ChromiumImpl();
  // Brave sync has encryption setup ready when sync chain created
  encryptable_user_types.Put(DEVICE_INFO);
  encryptable_user_types.Put(HISTORY);
  encryptable_user_types.Put(AI_CHAT_CONVERSATION);
  return encryptable_user_types;
}

}  // namespace syncer
