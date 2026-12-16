// The catch22 C library's single entry point (catch22.h) is shared by every
// catch22 wrapper so that they all behave identically: z-scoring, masking and
// NaN/Inf handling all happen inside catch22_compute*, so nothing here
// transforms the input or the output.

#include <limits.h>

#define R_NO_REMAP
#include <R.h>
#include <Rinternals.h>

#include "catch22.h"

static int series_length(SEXP x)
{
  if (XLENGTH(x) > INT_MAX) {
    Rf_error("the time series is too long");
  }
  return (int) XLENGTH(x);
}

// catch22_compute(): all 22 (or 24) features of a time series, as
// list(values, masked, ok)
SEXP C_catch22_compute(SEXP x, SEXP catch24, SEXP mask_nans)
{
  const int n = series_length(x);
  const int c24 = Rf_asLogical(catch24);
  const int mask = Rf_asLogical(mask_nans);
  const int nOut = catch22_n_features(c24);
  double out[CATCH24_N_FEATURES];
  int masked[CATCH24_N_FEATURES];

  const int status = catch22_compute(REAL_RO(x), n, c24, mask, out, masked);

  const char *names[] = {"values", "masked", "ok", ""};
  SEXP res = PROTECT(Rf_mkNamed(VECSXP, names));
  double *values = REAL(SET_VECTOR_ELT(res, 0, Rf_allocVector(REALSXP, nOut)));
  int *isMasked = LOGICAL(SET_VECTOR_ELT(res, 1, Rf_allocVector(LGLSXP, nOut)));
  for (int i = 0; i < nOut; i++) {
    values[i] = out[i];
    isMasked[i] = masked[i] != 0;
  }
  SET_VECTOR_ELT(res, 2, Rf_ScalarLogical(status == CATCH22_OK));
  UNPROTECT(1);
  return res;
}

// catch22_compute_feature(): one feature (0-based index) of a time series, as
// list(value, masked, ok)
SEXP C_catch22_compute_feature(SEXP x, SEXP index, SEXP mask_nans)
{
  const int i = Rf_asInteger(index);
  if (i < 0 || i >= CATCH24_N_FEATURES) {
    Rf_error("feature index out of range");
  }
  const int n = series_length(x);
  const int mask = Rf_asLogical(mask_nans);
  double out;
  int masked;

  const int status = catch22_compute_feature(REAL_RO(x), n, i, mask, &out, &masked);

  const char *names[] = {"value", "masked", "ok", ""};
  SEXP res = PROTECT(Rf_mkNamed(VECSXP, names));
  SET_VECTOR_ELT(res, 0, Rf_ScalarReal(out));
  SET_VECTOR_ELT(res, 1, Rf_ScalarLogical(masked != 0));
  SET_VECTOR_ELT(res, 2, Rf_ScalarLogical(status == CATCH22_OK));
  UNPROTECT(1);
  return res;
}

// The features' names, short names, catch22 v0.x names and hctsa calls, in the
// order of catch22_compute(), as a data frame
SEXP C_catch22_feature_table(SEXP catch24)
{
  const int nOut = catch22_n_features(Rf_asLogical(catch24));
  const char *names[] = {"name", "short_name", "legacy_name", "hctsa_call", ""};
  SEXP res = PROTECT(Rf_mkNamed(VECSXP, names));
  SEXP name = SET_VECTOR_ELT(res, 0, Rf_allocVector(STRSXP, nOut));
  SEXP shortName = SET_VECTOR_ELT(res, 1, Rf_allocVector(STRSXP, nOut));
  SEXP legacyName = SET_VECTOR_ELT(res, 2, Rf_allocVector(STRSXP, nOut));
  SEXP hctsaCall = SET_VECTOR_ELT(res, 3, Rf_allocVector(STRSXP, nOut));
  for (int i = 0; i < nOut; i++) {
    SET_STRING_ELT(name, i, Rf_mkChar(catch22_feature_name(i)));
    SET_STRING_ELT(shortName, i, Rf_mkChar(catch22_short_name(i)));
    SET_STRING_ELT(legacyName, i, Rf_mkChar(catch22_legacy_name(i)));
    SET_STRING_ELT(hctsaCall, i, Rf_mkChar(catch22_hctsa_call(i)));
  }

  SEXP rowNames = PROTECT(Rf_allocVector(INTSXP, 2));
  INTEGER(rowNames)[0] = NA_INTEGER;
  INTEGER(rowNames)[1] = -nOut;
  Rf_setAttrib(res, R_ClassSymbol, Rf_mkString("data.frame"));
  Rf_setAttrib(res, R_RowNamesSymbol, rowNames);
  UNPROTECT(2);
  return res;
}

// The (0-based) index of the feature with this long or short name, or -1
SEXP C_catch22_feature_index(SEXP name)
{
  if (XLENGTH(name) != 1) {
    Rf_error("feature must be a single feature name");
  }
  return Rf_ScalarInteger(catch22_feature_index(CHAR(STRING_ELT(name, 0))));
}
