// Ci tested the hand pump on her father's boat and found that a glass
// diving bell could keep a seed of air in a flood. Old roof chambers in
// the same mainland, no teleport or second collision map. Offsets in art px.
constexpr Route paths[]={
    {4,{{{23,89,true},{35,92,false},{48,87,true},{61,91,false}}}},
    {5,{{{23,88,true},{32,92,false},{42,86,true,12},{52,92,false},{64,88,true}}}},
    {5,{{{23,86,true},{41,92,false,0,11},{33,87,true},{49,88,true,18},{60,92,false}}}},
    {6,{{{23,90,true},{29,86,true,13},{38,91,false},{52,87,true},{45,92,false},{61,86,true,12}}}},
    {6,{{{23,86,true},{32,92,false,9},{40,86,true,0,14},{49,92,false},{57,87,true,16},{65,91,false}}}},
    {5,{{{8,87,true},{15,92,false},{25,86,true,9},{33,91,false,14},{17,87,true}}}},
    {7,{{{23,87,true},{33,92,false,12},{41,86,true,7},{51,92,false},{62,86,true,11},{54,91,false,10},{67,89,true}}}}
};
// Ribs are the mouths of chimneys, integral to their vaults. Their
// positions leave a continuous footway beneath, even at low tide.
constexpr Rib cuts[][4]={
    {{29,90,false,2},{42,91,true},{55,89,false,2},{}},
    {{27,90,true},{37,91,false},{48,91,true,2},{59,90,false}},
    {{28,92,false},{37,90,true},{45,92,false},{56,91,true}},
    {{32,90,false},{41,91,true},{49,90,false},{57,91,true}},
    {{27,91,true,2},{35,92,false},{45,90,true,2},{54,91,false}},
    {{12,91,false},{21,89,true},{29,92,false},{}},
    {{27,90,true},{37,91,false,2},{46,92,true},{58,91,false,2}}
};
