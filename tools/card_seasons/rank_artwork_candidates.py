#!/usr/bin/env python3
"""DOC-095-aware ranking helpers for real football-photo discovery candidates."""
import re, unicodedata
HARD_REJECT_TERMS={"portrait","headshot","mugshot","passport photo","profile picture","studio portrait","face close up","close-up portrait"}
NEGATIVE_FRAME_TERMS={"selfie","avatar","illustration","render","drawing","fan art"}
POSITIVE_FRAME_TERMS={"full body":0.12,"full-length":0.12,"whole body":0.12,"action":0.08,"match action":0.10,"celebration":0.08,"dribbling":0.08,"shooting":0.08,"tackling":0.07,"team":0.04,"squad":0.04,"press conference":0.02}
POSE_TERMS={"celebrating","celebration","running","sprinting","dribbling","shooting","passing","tackling","jumping","lifting trophy","pointing","arms raised","sliding"}
LIGHT_TERMS={"stadium lights","floodlights","night match","sunlight","backlit","dramatic lighting"}
def _norm(value):
 value=unicodedata.normalize("NFKD",str(value or "")).encode("ascii","ignore").decode()
 return re.sub(r"[^a-z0-9]+"," ",value.lower()).strip()
def build_query_variants(subject_name,moment,season_label=""):
 base=" ".join(x.strip() for x in (subject_name,moment,season_label,"football") if x and x.strip())
 return [base+" match action full body",base+" celebration stadium",base+" iconic photograph",base+" team moment"]
def rank_candidate(item,subject_name,moment):
 title=_norm(item.get("title")); description=_norm(item.get("description")); text=(title+" "+description).strip()
 subject=set(_norm(subject_name).split()); moment_tokens=set(_norm(moment).split()); words=set(text.split())
 subject_ratio=len(subject & words)/max(1,len(subject)); moment_ratio=len(moment_tokens & words)/max(1,len(moment_tokens))
 width,height=item.get("width") or 0,item.get("height") or 0; pixels=width*height
 resolution=min(1.0,pixels/(2400*1600)) if pixels else 0.0
 aspect=width/height if width and height else 0.0; portrait_like=bool(aspect and aspect<0.78)
 explicit_portrait=any(term in text for term in HARD_REJECT_TERMS); negative=any(term in text for term in NEGATIVE_FRAME_TERMS)
 positive_frame=sum(weight for term,weight in POSITIVE_FRAME_TERMS.items() if term in text)
 pose=0.08 if any(term in text for term in POSE_TERMS) else 0.0
 lighting=0.04 if any(term in text for term in LIGHT_TERMS) else 0.0
 frame=0.08 if aspect>=0.95 else (0.04 if aspect>=0.78 else (-0.18 if portrait_like else 0.0))
 semantic_priority=min(subject_ratio,moment_ratio)\n score=0.42*subject_ratio+0.30*moment_ratio+0.12*resolution+positive_frame+pose+lighting+frame-(0.25 if negative else 0.0)
 reasons=[]
 if explicit_portrait: reasons.append("explicit_portrait_or_headshot")
 if negative: reasons.append("non_photographic_or_avatar_term")
 if width and height and (width<320 or height<240): reasons.append("below_minimum_dimensions")
 return {"score":round(max(0.0,min(1.0,score)),4),"hardReject":bool(reasons),"hardRejectReasons":reasons,
 "signals":{"subjectTextMatch":round(subject_ratio,4),"momentTextMatch":round(moment_ratio,4),"semanticPriority":round(semantic_priority,4),"resolution":round(resolution,4),"aspectRatio":round(aspect,4) if aspect else None,"portraitLike":portrait_like,"poseKeywordSignal":bool(pose),"lightingKeywordSignal":bool(lighting),"frameKeywordBonus":round(positive_frame,4)},
 "reviewRequired":True,"identityVerified":False,"momentVerified":False}
def rank_candidates(items,subject_name,moment):
 ranked=[{**item,**rank_candidate(item,subject_name,moment)} for item in items]
 return sorted(ranked,key=lambda x:(x["hardReject"],-x["signals"]["semanticPriority"],-x["signals"]["subjectTextMatch"],-x["signals"]["momentTextMatch"],-x["score"],str(x.get("title",""))))
