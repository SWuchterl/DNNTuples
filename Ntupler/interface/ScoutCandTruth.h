#ifndef NTUPLER_INTERFACE_SCOUTCANDTRUTH_H_
#define NTUPLER_INTERFACE_SCOUTCANDTRUTH_H_

#include <vector>
#include "DataFormats/HepMCCandidate/interface/GenParticle.h"
#include "DataFormats/ParticleFlowCandidate/interface/PFCandidate.h"
#include "DataFormats/PatCandidates/interface/PackedGenParticle.h"

namespace deepntuples {

// Origin of the generator particle that is matched to a PF candidate
enum class CandOrigin { None = 0, Primary = 1, B = 2, BtoC = 3, C = 4, Tau = 5 };

struct CandTruth {
  float hsFrac = 0;               // fraction of the candidate pT that comes from the main collision
  int origin = 0;                 // CandOrigin of the leading matched generator particle
  int vertex = -1;                // -1: not matched, 0: primary, >0: 1 + key of the weakly decayed b/c hadron or tau in prunedGenParticles
};

// Matches PF candidates to the stable generator particles of the main collision (MiniAOD has no pileup generator particles)
std::vector<CandTruth> matchCandTruth(const reco::PFCandidateCollection& cands, const pat::PackedGenParticleCollection& gens);

}  // namespace deepntuples

#endif
