/*
 * TreeWriter.h
 *
 * Class to help with tree writing.
 *
 */

#ifndef NTUPLECOMMONS_INTERFACE_TREEWRITER_H_
#define NTUPLECOMMONS_INTERFACE_TREEWRITER_H_

#include <regex>
#include <string>
#include <vector>
#include <TString.h>
#include <TTree.h>

namespace deepntuples {

class TreeWriter {

public :
  TreeWriter(TTree *tree, const char *treename="tree", bool isRead=false): fTreeName(treename), fTree(tree), fRead(isRead) {
    if (!isRead) fTree->SetName(fTreeName.Data());
  }

  ~TreeWriter() { delete fTree; }

  TString getTreeName() const { return fTreeName; }
  void    setTreeName(TString n) { fTreeName = n;  fTree->SetName(fTreeName.Data()); }
  void    fill() { fTree->Fill();  }
  void    setDropBranches(const std::string& pattern) { fDrop = pattern; fHasDrop = !pattern.empty(); }
  TTree   *getTree() { return fTree; }

  template<class T>
  void    book(const char *name, T& var, const char *type)  {
    if (dropped(name)) return;
    if(fRead){
      fTree->SetBranchAddress(name, &var);
    }else{
      fTree->Branch(name, &var, TString(name).Append("/").Append(type).Data(), /*bufsize=32000*/1024000);
    }
  }

  template<class T>
  void    book(const char *name, std::vector<T>& varv) {
    if (dropped(name)) return;
    if(fRead){
      fTree->SetBranchAddress(name, &varv);
    }else{
      fTree->Branch(name, &varv, /*bufsize=32000*/1024000);
    }
  }

protected :
  bool dropped(const char *name) const { return fHasDrop && std::regex_match(name, fDrop); }

  TString fTreeName;
  TTree   *fTree;
  bool    fRead;
  std::regex fDrop;
  bool    fHasDrop = false;

}; // TreeWriter



} /* namespace deepntuples */

#endif /* NTUPLECOMMONS_INTERFACE_TREEWRITER_H_ */
