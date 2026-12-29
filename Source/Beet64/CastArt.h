#pragma once
#include "OrchardMesh.h"

namespace orchard
{
// Characters stand on Z=0 and face +X. Both boss batches share that pivot.
// Boss 8's appendages are a rotor that can spin freely around Z. For the
// other bosses, use small swings to keep the joints seated in the body.
void BossModel(Batch& body, Batch& appendages, int id);
const TCHAR* BossName(int id);

// Uses the same loaded nursery mesh as the player. Variants cycle every four.
void BabyModel(Batch& m, int variant);

// The key spins about its centre.
void CastleKeyModel(Batch& m);
}
