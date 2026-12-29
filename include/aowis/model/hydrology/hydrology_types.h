#ifndef AOWIS_MODEL_HYDROLOGY_TYPES_H
#define AOWIS_MODEL_HYDROLOGY_TYPES_H

enum class HydrologySubcatchmentOutletType
{
    // The runoff leaves the model.
    None,
    DrainageNode,
    Subcatchment
};

enum class HydrologyInternalRouting
{
    // Both parts of the subcatchment drain directly to the outlet.
    None,
    // Runoff from the impervious part flows over the pervious part.
    ImperviousToPervious,
    PerviousToImpervious
};

enum class HydrologyInfiltrationMethod
{
    Horton,
    // Horton, but counting only the infiltration above the minimum rate.
    ModifiedHorton,
    GreenAmpt,
    // Green-Ampt, but low rainfall doesn't use up the soil moisture deficit.
    ModifiedGreenAmpt,
    CurveNumber
};

#endif // AOWIS_MODEL_HYDROLOGY_TYPES_H
