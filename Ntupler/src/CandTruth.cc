#include "DeepNTuples/Ntupler/interface/CandTruth.h"

#include <algorithm>
#include <cmath>
#include <tuple>
#include "DataFormats/Math/interface/deltaR.h"

namespace deepntuples {

namespace {
  constexpr float kChargedDR = 0.02, kChargedPtTol = 0.3, kPhotonDR = 0.1, kNeutralDR = 0.2, kMaxEta = 3.2;

  bool hasQuark(int pdgId, int q) {
    const int id = std::abs(pdgId) % 10000;
    return std::abs(pdgId) > 100 && (id / 1000 == q || (id / 1000 == 0 && (id / 100) % 10 == q));
  }

  bool isQuarkonium(int pdgId) {
    const int id = std::abs(pdgId) % 1000;
    return (std::abs(pdgId) / 1000) % 10 == 0 && id / 100 == (id / 10) % 10 && id / 100 >= 4;
  }

  // false for particles that go to another particle of the same kind first (B* -> B, D* -> D, tau -> tau gamma)
  template <class F>
  bool isLast(const reco::GenParticle& p, F isKind) {
    if (!isKind(p.pdgId()))
      return false;
    for (size_t i = 0; i < p.numberOfDaughters(); ++i)
      if (isKind(p.daughter(i)->pdgId()))
        return false;
    return true;
  }

  void setOrigin(const pat::PackedGenParticle& gen, CandTruth& t) {
    bool b = false, c = false, tau = false;
    int vertex = 0;
    for (reco::GenParticleRef m = gen.motherRef(); m.isNonnull() && m.isAvailable(); m = m->motherRef(0)) {
      const bool isB = isLast(*m, [](int id) { return hasQuark(id, 5) && !isQuarkonium(id); });
      const bool isC = isLast(*m, [](int id) { return hasQuark(id, 4) && !hasQuark(id, 5) && !isQuarkonium(id); });
      const bool isTau = isLast(*m, [](int id) { return std::abs(id) == 15; });
      if ((isB || isC || isTau) && vertex == 0)
        vertex = 1 + m.key();
      b |= isB;
      c |= isC;
      tau |= isTau;
      if (m->numberOfMothers() == 0)
        break;
    }
    t.vertex = vertex;
    t.origin = int(b ? (c ? CandOrigin::BtoC : CandOrigin::B) : c ? CandOrigin::C : tau ? CandOrigin::Tau : CandOrigin::Primary);
  }
}  // namespace

std::vector<CandTruth> matchCandTruth(const std::vector<const reco::Candidate*>& cands, const pat::PackedGenParticleCollection& gens) {
  std::vector<CandTruth> truth(cands.size());
  std::vector<bool> used(gens.size(), false);
  auto skip = [&](const pat::PackedGenParticle& g) {
    const int id = std::abs(g.pdgId());
    return id == 12 || id == 14 || id == 16 || std::abs(g.eta()) > kMaxEta;
  };

  // charged: one-to-one, nearest pairs first
  std::vector<std::tuple<float, size_t, size_t>> pairs;
  for (size_t i = 0; i < cands.size(); ++i) {
    if (cands[i]->charge() == 0)
      continue;
    for (size_t j = 0; j < gens.size(); ++j) {
      if (gens[j].charge() != cands[i]->charge() || skip(gens[j]))
        continue;
      const float dr = reco::deltaR(*cands[i], gens[j]);
      if (dr < kChargedDR && std::abs(cands[i]->pt() / gens[j].pt() - 1) < kChargedPtTol)
        pairs.emplace_back(dr, i, j);
    }
  }
  std::sort(pairs.begin(), pairs.end());
  for (const auto& [dr, i, j] : pairs) {
    if (used[j] || truth[i].hsFrac > 0)
      continue;
    used[j] = true;
    truth[i].hsFrac = 1;
    setOrigin(gens[j], truth[i]);
  }

  // neutral: the pT of each remaining generator particle (also charged ones without a track) fills the nearest neutral
  // candidates up to their pT; a candidate of the other type (photon / neutral hadron) counts as twice as far away
  std::vector<size_t> order;
  for (size_t j = 0; j < gens.size(); ++j)
    if (!used[j] && !skip(gens[j]) && std::abs(gens[j].pdgId()) != 13)
      order.push_back(j);
  std::sort(order.begin(), order.end(), [&](size_t a, size_t b) { return gens[a].pt() > gens[b].pt(); });
  std::vector<float> sumPt(cands.size(), 0), maxPt(cands.size(), 0);
  std::vector<int> leading(cands.size(), -1);
  for (size_t j : order) {
    const bool genIsEM = gens[j].pdgId() == 22 || std::abs(gens[j].pdgId()) == 11;
    std::vector<std::pair<float, size_t>> near;
    for (size_t i = 0; i < cands.size(); ++i) {
      if (cands[i]->charge() != 0 || std::abs(cands[i]->eta() - gens[j].eta()) > kNeutralDR)
        continue;
      const float dist = reco::deltaR(*cands[i], gens[j]) * ((cands[i]->pdgId() == 22) == genIsEM ? 1 : 2);
      if (dist < (genIsEM ? kPhotonDR : kNeutralDR))
        near.emplace_back(dist, i);
    }
    std::sort(near.begin(), near.end());
    float left = gens[j].pt();
    for (const auto& [dist, i] : near) {
      const float add = std::min<float>(left, cands[i]->pt() - sumPt[i]);
      if (add <= 0)
        continue;
      sumPt[i] += add;
      left -= add;
      if (add > maxPt[i]) {
        maxPt[i] = add;
        leading[i] = j;
      }
    }
  }
  for (size_t i = 0; i < cands.size(); ++i) {
    if (leading[i] < 0)
      continue;
    truth[i].hsFrac = std::min(1.f, float(sumPt[i] / cands[i]->pt()));
    setOrigin(gens[leading[i]], truth[i]);
  }
  return truth;
}

}  // namespace deepntuples
