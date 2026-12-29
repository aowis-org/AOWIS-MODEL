#ifndef AOWIS_MODEL_DRAINAGE_TYPES_H
#define AOWIS_MODEL_DRAINAGE_TYPES_H

enum class DrainageNodeOutfallBoundaryType
{
    // Critical or normal depth in the connecting conduit, whichever is lower.
    FreeOutfall,
    // Normal depth in the connecting conduit.
    NormalDepth,
    // Constant receiving water surface.
    FixedHead
};

enum class DrainageNodeStorageGeometryInputType
{
    UniformArea,
    AreaCurve
};

enum class DrainageLinkConduitShape
{
    Circular,
    // Standard egg, width 2/3 of the height.
    Egg,
    // Standard horseshoe, width equal to the height.
    Horseshoe,
    RectangularClosed,
    RectangularOpen
};

enum class DrainageLinkPumpDefinitionType
{
    // Flow depends on the head difference between both nodes.
    HeadCurve,
    // Flow depends on the water depth at the from-node. The flow of a curve
    // point applies up to its depth, as with several pumps switching on.
    DepthCurveStepped,
    // As above, interpolated between the points (variable speed).
    DepthCurveContinuous,
    // Pumps whatever flows into the from-node. No curve.
    Ideal
};

enum class DrainageLinkPumpInitialStatus
{
    On,
    Off
};

enum class DrainageLinkWeirType
{
    Transverse,
    VNotch
};

enum class DrainageLinkOrificePosition
{
    Side,
    Bottom
};

enum class DrainageLinkOrificeShape
{
    Circular,
    Rectangular
};

#endif // AOWIS_MODEL_DRAINAGE_TYPES_H
