#define R_NO_REMAP
#include <R.h>
#include <Rinternals.h>
#include <R_ext/Rdynload.h>

extern SEXP C_catch22_compute(SEXP x, SEXP catch24, SEXP mask_nans);
extern SEXP C_catch22_compute_feature(SEXP x, SEXP index, SEXP mask_nans);
extern SEXP C_catch22_feature_table(SEXP catch24);
extern SEXP C_catch22_feature_index(SEXP name);

static const R_CallMethodDef CallEntries[] = {
  {"C_catch22_compute", (DL_FUNC) &C_catch22_compute, 3},
  {"C_catch22_compute_feature", (DL_FUNC) &C_catch22_compute_feature, 3},
  {"C_catch22_feature_table", (DL_FUNC) &C_catch22_feature_table, 1},
  {"C_catch22_feature_index", (DL_FUNC) &C_catch22_feature_index, 1},
  {NULL, NULL, 0}
};

void R_init_Rcatch22(DllInfo *dll)
{
  R_registerRoutines(dll, NULL, CallEntries, NULL, NULL);
  R_useDynamicSymbols(dll, FALSE);
  R_forceSymbols(dll, TRUE);
}
