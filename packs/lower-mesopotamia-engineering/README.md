# Lower Mesopotamia engineering grid

This generated World Pack exercises M10 regional capacity at the canonical
10-arc-minute dimensions (`36 x 30 = 1,080` cells). It is not historical GIS
data and must never be cited as a reconstruction of Mesopotamia.

The two river corridors, physical values, population distribution, and twelve
high-weight centers are synthetic engineering fixtures. They test whether the
runtime can load and conserve 100,000 people distributed across hundreds of
cells, form a sparse settlement network, and complete a long replay. Its
schema-10 manifest also supplies synthetic annual climate variability,
persistence, spatial coherence, and production sensitivity for the M12.1
engineering test, plus M12.2 hazard, footprint, duration, cascade, damage, and
recovery priors. Those values are Class D engineering choices, not reconstructed
climate or event frequencies.

Regenerate `world.json` and `manifest.json` with:

```sh
python3 tools/generate_lower_mesopotamia_engineering.py
```

Historical validation begins only after these fields are replaced by sourced,
licensed, hashed geography and archaeological initial conditions.
