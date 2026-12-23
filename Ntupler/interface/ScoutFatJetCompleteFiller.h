/*
 * ScoutFatJetCompleteFiller.h
 *
 *  Created on: Mar 2, 2025
 *      Author: colizz
 */

#ifndef NTUPLER_INTERFACE_SCOUTFATJETCOMPLETEFILLER_H_
#define NTUPLER_INTERFACE_SCOUTFATJETCOMPLETEFILLER_H_

#include "DataFormats/Common/interface/ValueMap.h"
#include "DataFormats/JetMatching/interface/JetFlavourInfoMatching.h"
#include "DeepNTuples/NtupleCommons/interface/NtupleBase.h"
#include "DeepNTuples/FatJetHelpers/interface/FatJetMatching.h"
#include "DeepNTuples/Ntupler/interface/ScoutCandTruth.h"
 
namespace deepntuples {
 
class ScoutFatJetCompleteFiller: public NtupleBase {
public:
  ScoutFatJetCompleteFiller() : ScoutFatJetCompleteFiller("", 0.8) {}
  ScoutFatJetCompleteFiller(std::string branchName, double jetR=0.8) : NtupleBase(branchName, jetR) {
    if (jetR == 1.5){
      isAK15_ = true;
    }
  }
  virtual ~ScoutFatJetCompleteFiller() {}
 
  // get input parameters from the cfg file
  virtual void readConfig(const edm::ParameterSet& iConfig, edm::ConsumesCollector && cc) override;
 
  // read event content or event setup for each event
  virtual void readEvent(const edm::Event& iEvent, const edm::EventSetup& iSetup) override;
 
protected:
  // declare the data branches (name, type, default values)
  virtual void book() override;
  // fill the branches
  virtual bool fill(const pat::Jet &jet, size_t jetidx, const JetHelper &jet_helper) override;
 
private:

  FatJetMatching fjmatch_;
  bool isHVV2DVarMassSample_ = false;
  bool isTrainSample_ = false;
  bool isMDTagger_ = true;
  bool isAK15_ = false;

  bool debug_ = false;

  // value maps (for aux features of scouting jets and PF cands)
  std::map<std::string, edm::EDGetTokenT<edm::ValueMap<float>>> value_map_float_tokens_;
  std::map<std::string, edm::Handle<edm::ValueMap<float>>>      value_map_float_handles_;
  std::map<std::string, edm::EDGetTokenT<edm::ValueMap<int>>>   value_map_int_tokens_;
  std::map<std::string, edm::Handle<edm::ValueMap<int>>>        value_map_int_handles_;
  std::vector<std::string> value_map_float_names_ = {
    // jet tagging probabilities
    "scoutingFatPFJetReclusterParticleNetJetTags:probQCDall",
    "scoutingFatPFJetReclusterParticleNetJetTags:probHbb",
    "scoutingFatPFJetReclusterParticleNetJetTags:probHcc",
    "scoutingFatPFJetReclusterParticleNetJetTags:probHqq",
    // soft drop mass
    "scoutingFatPFJetReclusterSoftDropMass",
    // regressed mass
    "scoutingFatPFJetReclusterParticleNetMassRegressionJetTags:mass",
    // substructure variables
    "scoutingFatPFJetReclusterEcfNbeta1:ecfN2",
    "scoutingFatPFJetReclusterEcfNbeta1:ecfN3",
    "scoutingFatPFJetReclusterNjettiness:tau1",
    "scoutingFatPFJetReclusterNjettiness:tau2",
    "scoutingFatPFJetReclusterNjettiness:tau3",
    "scoutingFatPFJetReclusterNjettiness:tau4",
    // scouting pf features
    "scoutingPFCandidate:normchi2",
    "scoutingPFCandidate:dz",
    "scoutingPFCandidate:dxy",
    "scoutingPFCandidate:dzsig",
    "scoutingPFCandidate:dxysig",
    "scoutingPFCandidate:trkPt",
    "scoutingPFCandidate:trkEta",
    "scoutingPFCandidate:trkPhi"
  };
  std::vector<std::string> value_map_float_names_AK15_ = {
    // jet tagging probabilities
    "scoutingFatPFJet15ReclusterParticleNetJetTags:probQCDall",
    "scoutingFatPFJet15ReclusterParticleNetJetTags:probHbb",
    "scoutingFatPFJet15ReclusterParticleNetJetTags:probHcc",
    "scoutingFatPFJet15ReclusterParticleNetJetTags:probHqq",
    // glopart
    "scoutingFatPFJet15ReclusterGlobalParticleTransformerJetTags:probQCD",
    "scoutingFatPFJet15ReclusterGlobalParticleTransformerJetTags:probXbb",
    "scoutingFatPFJet15ReclusterGlobalParticleTransformerJetTags:probXcc",
    "scoutingFatPFJet15ReclusterGlobalParticleTransformerJetTags:probXqq",
    "scoutingFatPFJet15ReclusterGlobalParticleTransformerJetTags:massCorrResonance",
    // soft drop mass
    "scoutingFatPFJet15ReclusterSoftDropMass",
    // regressed mass
    "scoutingFatPFJet15ReclusterParticleNetMassRegressionJetTags:mass",
    // substructure variables
    "scoutingFatPFJet15ReclusterEcfNbeta1:ecfN2",
    "scoutingFatPFJet15ReclusterEcfNbeta1:ecfN3",
    "scoutingFatPFJet15ReclusterNjettiness:tau1",
    "scoutingFatPFJet15ReclusterNjettiness:tau2",
    "scoutingFatPFJet15ReclusterNjettiness:tau3",
    "scoutingFatPFJet15ReclusterNjettiness:tau4",
    // scouting pf features
    "scoutingPFCandidate:normchi2",
    "scoutingPFCandidate:dz",
    "scoutingPFCandidate:dxy",
    "scoutingPFCandidate:dzsig",
    "scoutingPFCandidate:dxysig",
    "scoutingPFCandidate:trkPt",
    "scoutingPFCandidate:trkEta",
    "scoutingPFCandidate:trkPhi"
  };
  std::vector<std::string> value_map_int_names_ = {
    "scoutingPFCandidate:lostInnerHits",
    "scoutingPFCandidate:quality",
    "scoutingPFCandidate:vertexIndex",
  };

  // gen particles (for gen matching)
  edm::EDGetTokenT<reco::GenParticleCollection> genParticlesToken_;
  edm::Handle<reco::GenParticleCollection> genParticlesHandle;

  // ghost-associated b/c hadrons of the scouting jets (for the QCD labels)
  edm::EDGetTokenT<reco::JetFlavourInfoMatchingCollection> jetFlavourInfosToken_;
  edm::Handle<reco::JetFlavourInfoMatchingCollection> jetFlavourInfosHandle_;

  // truth of the scouting PF candidates (index = key in the scouting PF collection)
  edm::EDGetTokenT<reco::PFCandidateCollection> scoutCandsToken_;
  edm::EDGetTokenT<pat::PackedGenParticleCollection> packedGenToken_;
  std::vector<CandTruth> candTruth_;


  // the following labels should syncronized with the ones in FatJetInfoFiller
  // (for scouting jets, we do jet matching again)
  std::vector<std::string> labelTop_ = {
    "bWcs", "bWqq", "bWc", "bWs", "bWq", "bWev", "bWmv", "bWtauev", "bWtaumv", "bWtauhv",
    "Wcs", "Wqq", "Wev", "Wmv", "Wtauev", "Wtaumv", "Wtauhv"};
  std::vector<std::string> labelW_ = {"cs", "qq", "ev", "mv", "tauev", "taumv", "tauhv"};
  std::vector<std::string> labelZ_ = {"bb", "cc", "ss", "qq"};
  std::vector<std::string> labelH2p_ = {
    "bb", "cc", "ss", "qq", "bc", "bs", "cs", "gg",
    "ee", "mm", "tauhtaue", "tauhtaum", "tauhtauh"};
  std::vector<std::string> labelHWW_ = {
    "cscs", "csqq", "qqqq",
    "csc", "css", "csq", "qqc", "qqs", "qqq",
    "csev", "qqev", "csmv", "qqmv", "cstauev", "qqtauev", "cstaumv", "qqtaumv", "cstauhv", "qqtauhv"};
  std::vector<std::string> labelHZZ_ = {
    "bbbb", "bbcc", "bbss", "bbqq", "cccc", "ccss", "ccqq", "ssss", "ssqq", "qqqq",
    "bbb", "bbc", "bbs", "bbq", "ccb", "ccc", "ccs", "ccq", "ssb", "ssc", "sss", "ssq", "qqb", "qqc", "qqs", "qqq",
    "bbee", "bbmm", "bbe", "bbm", "bee", "bmm", "bbtauhtaue", "bbtauhtaum", "bbtauhtauh", "btauhtaue", "btauhtaum", "btauhtauh", "ccee", "ccmm", "cce", "ccm", "cee", "cmm", "cctauhtaue", "cctauhtaum", "cctauhtauh", "ctauhtaue", "ctauhtaum", "ctauhtauh", "ssee", "ssmm", "sse", "ssm", "see", "smm", "sstauhtaue", "sstauhtaum", "sstauhtauh", "stauhtaue", "stauhtaum", "stauhtauh", "qqee", "qqmm", "qqe", "qqm", "qee", "qmm", "qqtauhtaue", "qqtauhtaum", "qqtauhtauh", "qtauhtaue", "qtauhtaum", "qtauhtauh"};
  std::vector<std::string> labelQCD_ = {"bb", "cc", "b", "c", "others"};
  std::vector<std::string> labelH2pExt_ = {
    "btaue", "btaum", "btauh", "aa", "x5", "x6", "x7", "x8", "x9", "x10",
    "x11", "x12", "x13", "x14", "x15", "x16", "x17", "x18", "x19", "x20",
    "x21", "x22", "x23", "x24", "x25", "x26", "x27", "x28", "x29", "x30"}; // reserve 30 places
  std::vector<std::string> labelHHVExt_ = {
    "aabb", "aacc", "aass", "aaqq", "aabc", "aacs", "aabq", "aacq", "aasq", "aagg", "aaee", "aamm", "aatauhtaue", "aatauhtaum", "aatauhtauh",
    "aab", "aac", "aas", "aaq", "aag", "aae", "aam", "aataue", "aataum", "aatauh",
    "abb", "acc", "ass", "aqq", "abc", "acs", "abq", "acq", "asq", "agg", "aee", "amm", "atauhtaue", "atauhtaum", "atauhtauh"};
  std::vector<std::string> labels_ = {};

};
 
} /* namespace deepntuples */
 
#endif /* NTUPLER_INTERFACE_SCOUTFATJETCOMPLETEFILLER_H_ */
 