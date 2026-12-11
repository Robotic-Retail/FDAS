# FDAS and Automatic Sprinkler Design Parameters
## Recommended design targets for an industrial warehouse, liquid-soap operation, and cooking-oil storage/dispensing area

**Project context:** Existing industrial warehouse proposed for repurposing in Davao City, Philippines  
**Document date:** 11 December 2026  
**Status:** Preliminary engineering guidance — not a permit design or a substitute for BFP approval

---

## 1. Purpose and how to use this guide

This guide focuses on **recommended practical design targets**, rather than merely listing the broadest permitted ranges. It covers typical fire detection and alarm system (FDAS) devices and automatic sprinkler systems, with particular attention to ceiling height, device spacing, mounting position, and operational performance.

The numerical recommendations below are **starting points for preliminary layout and design coordination**. They are not universal code minima or maxima. The final design must be checked against:

1. The Philippine Fire Code of 2008 (Republic Act No. 9514) and its current Revised Implementing Rules and Regulations (RIRR).
2. The editions of NFPA 72, NFPA 13, NFPA 25, NFPA 30, and other standards accepted by the authority having jurisdiction (AHJ).
3. The listing, approval, installation instructions, and environmental limits of the exact devices selected.
4. The actual building geometry, occupancy classification, process hazards, storage commodity, storage height, and water supply.
5. BFP review and approval, and the requirements of the project’s fire protection engineer.

**Do not order devices or install systems from the example values alone.** A qualified fire protection designer must prepare the coordinated drawings, calculations, specifications, and acceptance-test plan.

### 1.1 Meaning of the labels used in this guide

| Label | Meaning |
|---|---|
| **Recommended target** | A practical preliminary design value suggested for planning. It is intentionally not presented as a universal code requirement. |
| **Code/listing check** | A value or condition that must be verified against the adopted standard and the exact listed product. |
| **Design-dependent** | There is no responsible universal number; the design depends on the actual hazard, geometry, or product listing. |
| **Do not assume** | A common shortcut that could produce an ineffective or non-compliant installation. |

### 1.2 Standards and editions

Use the editions formally accepted by BFP/AHJ for the project. NFPA standards are revised periodically, and requirements can change between editions. This guide uses commonly referenced NFPA design principles and identifies edition-sensitive details where relevant; it does not claim that every cited edition is the edition currently adopted in Davao City.

Key standards:

- **RA 9514 and Revised IRR:** Philippine fire safety requirements.
- **NFPA 72:** Fire alarm and signaling system design, installation, inspection, testing, and maintenance.
- **NFPA 13:** Installation of sprinkler systems.
- **NFPA 25:** Inspection, testing, and maintenance of water-based fire protection systems.
- **NFPA 30:** Flammable and combustible liquids code.
- **NFPA 10:** Portable fire extinguishers.

Official references are listed in [Section 15](#15-references).

---

## 2. Recommended preliminary design targets at a glance

These are **planning targets**, not a substitute for the detailed sections or applicable code checks.

| Device/system | Recommended preliminary target | Important qualification |
|---|---|---|
| Spot-type photoelectric smoke detector | On a smooth ceiling up to about 3 m high, begin with the traditional 9.1 m nominal spacing; for higher ceilings, use a reduced spacing study/design rather than automatically retaining 9.1 m | NFPA 72 does not provide a simple universal high-ceiling reduction table for smoke detectors. The Fire Protection Research Foundation's Phase II research proposes a height-based spacing equation up to 12.2 m; see Section 3. |
| High-ceiling spot smoke detection | Use the Phase II research equation as a conservative **preliminary layout aid**: `S(ft) = (70 - H(ft)) / 2`, for ceilings above 3 m and up to 12.2 m | Research guidance, not automatically an adopted NFPA 72 requirement. Validate with the designer, AHJ, detector manufacturer, airflow and fire scenario. |
| Projected-beam smoke detection | Use manufacturer-approved beam length and spacing; for high ceilings, review the Phase II research recommendation and the product listing | Beam spacing, beam height, alignment, and allowable obstruction are product- and design-dependent. |
| Heat detector | Select listed spacing based on detector type and ceiling height; where a detector is listed for 15.2 m spacing at a 3 m ceiling, apply the NFPA 72 height-reduction factor before layout | Do not assume every heat detector is listed for 15.2 m spacing. |
| Aspirating smoke detection (ASD) | Design sampling points and pipe network to the manufacturer's listed design software/rules; consider it where early warning, high ceilings, or difficult access justify it | No generic spacing or maximum height applies to all ASD systems. |
| Flame detector | Aim for clear, overlapping fields of view that cover the credible fire locations at the required detection distance | Do not specify a universal detector spacing or mounting height. |
| Ordinary-hazard standard-spray sprinklers | For early planning, consider a relatively regular grid around **3.0–3.6 m between heads**, while keeping each head's calculated coverage at or below the applicable limit | This is a conservative layout starting point, not a universal NFPA maximum or final layout. Confirm hazard, listing, ceiling construction, spacing, and hydraulic demand. |
| Standard-spray sprinkler deflector | For a typical unobstructed ceiling arrangement, position the deflector close to the ceiling within the exact NFPA 13 edition and sprinkler listing limits; many current standard-spray arrangements use a 25–300 mm range | The exact permitted range is edition-, construction-, and sprinkler-dependent. Do not apply one dimension to every sprinkler type. |
| Storage sprinkler protection | Determine from commodity, packaging, storage configuration, rack arrangement, and storage height before selecting the sprinkler type | A ceiling-only ordinary-hazard design may be unsuitable for high-piled or rack storage. |
| Sprinkler clearance below storage | Maintain at least the applicable code-required clearance; a common NFPA 13 benchmark is 457 mm (18 in) below standard spray sprinkler deflectors | Some storage arrangements and sprinkler types require different clearances. Verify the adopted edition and storage chapter. |

**Practical priority:** Establish the actual ceiling height, storage height, commodity, process ingredients, and water supply before choosing detector and sprinkler spacing.

---

# PART I — FIRE DETECTION AND ALARM SYSTEM

## 3. Spot-type smoke detectors

### 3.1 Preferred technology

For ordinary indoor warehouse and office spaces, a **listed photoelectric smoke detector** is a sensible starting candidate. Photoelectric detectors are widely used for general building smoke detection, but the actual selection must account for dust, humidity, aerosols, steam, process emissions, and airflow.

Do not assume photoelectric technology is suitable everywhere. A process room that produces persistent mist, steam, or airborne contamination may need a different detector technology or a different detection strategy.

### 3.2 Recommended spacing and ceiling height

For conventional smooth ceilings, the traditional NFPA 72 prescriptive reference is **nominal 9.1 m (30 ft) spacing**. That nominal spacing is not a promise that every detector protects a square 9.1 m by 9.1 m area in every ceiling configuration. Wall distances, partitions, beams, ceiling shape, airflow, and the applicable NFPA 72 rules still matter.

For ceilings above 3 m, the NFPA Fire Protection Research Foundation's 2023 Phase II report proposes a research-based spacing equation for spot-type smoke detectors up to 12.2 m:

```text
S(ft) = (70 - H(ft)) / 2
```

Where:

- `S` = proposed spacing between spot-type detectors, in feet.
- `H` = ceiling height, in feet.

Metric equivalent:

```text
S(m) = 0.1524 × (70 - H(ft)) / 2
```

For convenience, the following table converts the research equation into approximate metric values.

| Ceiling height | Research-derived preliminary spacing |
|---:|---:|
| 3.0 m | 9.1 m |
| 4.0 m | 8.7 m |
| 4.5 m | 8.4 m |
| 5.0 m | 8.0 m |
| 6.0 m | 7.6 m |
| 7.0 m | 7.2 m |
| 8.0 m | 6.7 m |
| 9.0 m | 6.2 m |
| 10.0 m | 5.7 m |
| 11.0 m | 5.2 m |
| 12.0 m | 4.7 m |

**Important:** The values are rounded approximations calculated from the equation in feet. At 40 ft (12.19 m), the proposed spacing is 15 ft (4.57 m). Do not extrapolate beyond 12.2 m; the research recommends performance-based design above that height.

### 3.3 Recommended layout approach

For a preliminary warehouse layout:

- **Ceiling at or below 3 m:** Start with nominal 9.1 m spacing only where the ceiling is smooth and the prescriptive layout conditions are met.
- **Ceiling above 3 m and up to 12.2 m:** Use a high-ceiling detection assessment. The Phase II equation is a useful conservative planning reference, but have the designer confirm the layout and AHJ acceptance.
- **Ceiling above 12.2 m:** Do not extrapolate the equation. Use performance-based engineering, a suitable beam/aspirating design, or another approved strategy.
- Keep detectors away from supply-air outlets and other locations where air movement can prevent smoke from reaching the sensing chamber.
- Do not locate detectors where normal process emissions, dust, steam, or aerosols are likely to cause repeated nuisance alarms.
- Consider beams, roof trusses, deep pockets, partitions, and shelving that can obstruct or redirect smoke movement.

### 3.4 Wall and obstruction considerations

The traditional smooth-ceiling layout generally places detectors so that no point on the ceiling is too far from a detector and no detector is too far from a wall. The familiar half-spacing wall rule is only a starting concept; NFPA 72 has additional rules for partitions, beams, sloped ceilings, and irregular geometries.

Do not apply a simple square grid through deep beams, roof trusses, or ceiling pockets without checking the applicable NFPA 72 rules.

### 3.5 Recommended smoke detector mounting position

- Prefer ceiling mounting where the approved design calls for it.
- Install according to the detector's orientation and mounting instructions.
- Avoid placing the detector directly in the path of a supply-air jet.
- Avoid locations close to exhaust outlets, open doors, or other air currents that can disturb smoke transport.
- Keep access available for testing, cleaning, and replacement.
- Use remote indicators where detectors are concealed or not readily visible, where required by the design/code.

There is no single universal maximum mounting height for all spot smoke detectors. High-ceiling performance and product listing matter.

---

## 4. Projected-beam smoke detectors

### 4.1 When to consider them

Projected-beam detectors can be useful in large, open areas where installing many spot detectors is difficult or expensive. Typical candidates include open warehouse bays and high-ceiling spaces.

### 4.2 Recommended design parameters

| Parameter | Recommended approach |
|---|---|
| Beam height | Install at the height and position required by the detector listing and the approved smoke-detection design. Do not assume the beam must always be at the roof line. |
| Beam length | Use a length comfortably within the manufacturer's listed operating range; do not design at the absolute maximum without justification. |
| Beam-to-beam spacing | Use the manufacturer's design guide and the applicable NFPA 72 provisions. Consider tighter spacing where the fire scenario, ceiling height, or obstructions justify it. |
| Alignment | Provide stable mounting and access for alignment and maintenance. |
| Obstructions | Avoid racks, cranes, ductwork, or stored goods crossing the optical path. |
| Environment | Check dust, condensation, vibration, sunlight, and temperature limits. |

The Fire Protection Research Foundation's Phase II work also examined beam spacing at high ceilings. Treat its recommendations as research guidance, not a substitute for the detector listing or AHJ-approved design.

### 4.3 Practical recommendation

For a high-bay warehouse, compare at least two concepts:

1. Spot-type smoke detection using a high-ceiling spacing design.
2. Projected-beam detection using a manufacturer-verified beam layout.

Compare device count, detection performance, maintenance access, susceptibility to obstruction, and lifecycle cost. A beam detector is not automatically better merely because the building is large.

---

## 5. Aspirating smoke detection (ASD)

ASD continuously draws air through a network of sampling pipes and analyzes it for smoke.

### 5.1 Recommended applications

Consider ASD where one or more of the following apply:

- Very early warning is important.
- The ceiling is high or difficult to access.
- The space contains sensitive equipment.
- Spot detectors are difficult to maintain.
- Sampling can be arranged near the likely smoke path or protected equipment.

### 5.2 Parameters

There is no generic sampling-hole spacing, pipe length, or maximum ceiling height suitable for every ASD product. Use the manufacturer's listed design method and software.

The design should document:

- Sampling-point locations and spacing.
- Pipe diameter, length, fittings, and network balance.
- Transport time from each sampling point.
- Airflow and pressure at sampling points.
- Alarm and alert thresholds.
- Filter and maintenance access.
- Environmental suitability.

Do not treat ASD sampling holes as ordinary spot detectors or apply the 9.1 m spot-detector spacing rule to them.

---

## 6. Heat detectors

### 6.1 When to use them

Heat detectors are often appropriate where smoke detection is likely to be unsuitable because of normal dust, steam, cooking/process aerosols, or other environmental conditions.

They are generally slower than smoke detectors at detecting many incipient fires. They should not automatically replace smoke detection throughout an occupied building.

Common types:

- Fixed-temperature.
- Rate-of-rise.
- Combination fixed-temperature/rate-of-rise.
- Linear heat detection cable.

### 6.2 Recommended detector selection

| Condition | Preliminary selection approach |
|---|---|
| Normal-temperature indoor room | Listed standard-temperature detector, provided normal ambient conditions are comfortably below its rating |
| Warm process room | Select a higher temperature rating only after measuring/establishing the maximum normal ambient temperature |
| Localized hot equipment | Consider a detector specifically positioned and rated for the local temperature environment |
| Long conveyor or cable route | Consider listed linear heat detection |
| Rapidly changing process temperature | Check whether rate-of-rise detection would cause nuisance alarms |

Do not choose a temperature rating solely because it is commonly available. The detector must tolerate normal ambient conditions but still respond appropriately to a fire.

### 6.3 Spacing and ceiling-height reduction

A common listed spacing for some spot heat detectors is 15.2 m (50 ft), but **the listed spacing of the actual model controls**.

NFPA 72 includes a ceiling-height spacing reduction for heat detectors on ceilings from 3 m to 9.1 m, before further applicable reductions for beams, joists, or sloped ceilings.

Commonly referenced reduction factors are:

| Ceiling height range | Multiply listed spacing by |
|---|---:|
| Up to 3.0 m | 1.00 |
| Over 3.0–3.7 m | 0.91 |
| Over 3.7–4.3 m | 0.84 |
| Over 4.3–4.9 m | 0.77 |
| Over 4.9–5.5 m | 0.71 |
| Over 5.5–6.1 m | 0.64 |
| Over 6.1–6.7 m | 0.58 |
| Over 6.7–7.3 m | 0.52 |
| Over 7.3–7.9 m | 0.46 |
| Over 7.9–8.5 m | 0.40 |
| Over 8.5–9.1 m | 0.34 |

Example only: if a particular detector is listed for 15.2 m spacing and the applicable ceiling-height factor is 0.64:

```text
Adjusted spacing = 15.2 m × 0.64 = 9.7 m
```

This example is not permission to use 15.2 m as the listed spacing for a detector that has a lower rating. Apply the actual detector listing and all other reductions required by the adopted NFPA 72 edition.

### 6.4 Recommended mounting position

Mount the detector on the ceiling or wall only where the listing and NFPA 72 permit. Evaluate beams, joists, pockets, and air movement. Do not place heat detectors next to heaters, hot pipes, cooking/process equipment, or other heat sources unless the detector selection and placement explicitly account for them.

---

## 7. Linear heat detection

Linear heat detection uses a cable or sensing element that detects heat along its route.

### Recommended applications

- Conveyor belts.
- Cable trays.
- Long process equipment.
- Selected storage or machinery hazards.
- Areas where point detectors cannot provide practical coverage.

### Recommended design approach

- Route the cable close enough to the hazard to detect the intended fire scenario, but protect it from routine mechanical damage.
- Follow the manufacturer's maximum support spacing, bend radius, temperature rating, and circuit-length limits.
- Select the alarm temperature based on the normal operating environment and the anticipated fire.
- Divide the system into identifiable zones where practical.
- Ensure the cable can be inspected and replaced.

There is no universal maximum cable spacing or maximum mounting height.

---

## 8. Flame detectors

Flame detectors identify radiation from a flame, using technologies such as UV, IR, UV/IR, or multispectrum IR.

### 8.1 When to consider them

They may be useful for a defined open-flame hazard, such as a process involving flammable liquid transfer or a location where rapid flame development is credible.

They are not a general replacement for smoke detection across an ordinary warehouse.

### 8.2 Recommended design parameters

| Parameter | Recommended approach |
|---|---|
| Field of view | Aim the detector at the credible fire locations and avoid blind spots. |
| Detection distance | Select a detector whose certified range exceeds the actual design distance for the specified test fire. Do not use the brochure's maximum range without checking the test-fire size and conditions. |
| Overlap | Provide overlapping fields of view where loss of one detector or an obstruction could leave a critical hazard unprotected. |
| Mounting | Mount rigidly and aim according to the manufacturer. |
| Obstructions | Keep the optical path clear of racks, partitions, equipment, and stored materials. |
| False-alarm sources | Assess welding, hot work, sunlight, radiant heaters, and other sources of UV/IR energy. |

There is no universal detector spacing or mounting height. Use the detector manufacturer's coverage diagrams and a hazard-specific layout.

---

## 9. Manual call points and notification appliances

### 9.1 Manual call points

Place manual call points where occupants can readily identify and reach them, particularly along exit routes and near exits, as required by the adopted code.

Recommended practice:

- Keep them visible and unobstructed.
- Do not hide them behind doors or stored goods.
- Use consistent signage.
- Confirm mounting height and travel distance against the applicable Philippine requirements and NFPA 72 edition.

Do not assume a mounting height from a generic online diagram; the adopted local requirement controls.

### 9.2 Audible and visual notification

Design notification for the actual acoustic and visual environment.

For an industrial facility, evaluate:

- Machinery noise.
- Hearing protection.
- Ambient light.
- Enclosed process rooms.
- High ceilings.
- Partitioned areas.
- Areas where workers may not see or hear a wall-mounted appliance.

Use sound-level and visible-notification calculations or measurements as required by the adopted NFPA 72 edition. Do not rely on the number of horns or strobes alone.

---

# PART II — AUTOMATIC SPRINKLER SYSTEM

## 10. First determine the hazard and storage arrangement

Do not choose sprinkler spacing before classifying the protected area.

At minimum, establish:

- Occupancy hazard classification.
- Actual commodities and packaging.
- Maximum storage height.
- Storage method: floor-piled, palletized, shelf, or rack.
- Rack configuration and flue spaces.
- Ceiling height and roof construction.
- Presence of plastics, aerosols, flammable/combustible liquids, or other special commodities.
- Available water flow and pressure.

A warehouse used for storage may need a different sprinkler design from an area used for simple processing, even when both are in the same building.

For high-piled or rack storage, the commodity and storage configuration can control the design. A standard ordinary-hazard ceiling grid must not be assumed adequate.

---

## 11. Standard-spray sprinkler layout: practical preliminary targets

### 11.1 Recommended spacing for early layout

For a preliminary layout in a space that has been confirmed to qualify for an **ordinary-hazard standard-spray sprinkler design**, a useful conservative starting grid is:

- **About 3.0–3.6 m between sprinkler heads**, measured along each row and between rows.
- Keep the calculated area assigned to each head within the applicable NFPA 13 limit and sprinkler listing.
- Use a tighter grid where the hazard, ceiling geometry, obstructions, or hydraulic design requires it.
- Do not expand the grid merely because the maximum permitted spacing appears to allow it.

This is a recommended planning target, not a universal code rule. The final layout must comply with the actual NFPA 13 edition and sprinkler listing.

### 11.2 Why spacing alone is insufficient

The designer must check all of the following:

1. Maximum permitted distance between sprinklers.
2. Maximum coverage area per sprinkler.
3. Minimum sprinkler spacing.
4. Distance from walls and partitions.
5. Deflector position below the ceiling or roof.
6. Obstruction rules for beams, joists, ducts, and equipment.
7. Sprinkler type, K-factor, response type, and listing.
8. Hydraulic calculations and water supply.

A grid can meet the head-to-head spacing but still exceed the permitted coverage area per head.

### 11.3 Illustrative layout check

Suppose a preliminary ordinary-hazard grid uses:

```text
3.3 m × 3.3 m = 10.89 m² per sprinkler
```

This is a planning illustration only. Confirm the permitted coverage area for the sprinkler and occupancy under the adopted NFPA 13 edition. The grid must also satisfy spacing, wall-distance, obstruction, and hydraulic requirements.

---

## 12. Sprinkler head types and selection

| Type | Typical use | Selection caution |
|---|---|---|
| Pendent | Below piping/ceiling | Confirm ceiling construction and deflector position |
| Upright | Above exposed piping | Confirm obstruction and discharge-pattern requirements |
| Sidewall | Suitable room layouts where listed | Not a general substitute for ceiling sprinklers |
| Extended coverage | Larger listed coverage areas | Must meet the product listing and specific occupancy conditions |
| CMSA / ESFR | Specific storage hazards | Requires commodity/storage criteria and hydraulic design |
| In-rack sprinklers | Certain rack-storage arrangements | Must coordinate with rack geometry, flues, and ceiling protection |

For an industrial warehouse with exposed roof structure, upright sprinklers may be considered. Pendent sprinklers may be considered where piping is below a ceiling. The final selection is based on the listed sprinkler, construction, obstructions, and approved design.

---

## 13. Sprinkler deflector position relative to the ceiling

The sprinkler deflector position is a critical dimension. It is not the same as the pipe elevation.

For standard-spray sprinklers under unobstructed construction, the permitted deflector-to-ceiling distance depends on the NFPA 13 edition, ceiling construction, sprinkler type, and listing. Some current standard-spray arrangements use a range of approximately **25–300 mm (1–12 in)**, but this must not be applied indiscriminately.

Recommended practice:

- Put the sprinkler deflector at the position specified by the exact listed sprinkler and applicable NFPA 13 rule.
- Keep the layout consistent across a ceiling area unless the design requires otherwise.
- Check beams, trusses, ducts, and other obstructions individually.
- Do not lower sprinklers to clear an obstruction without checking the applicable obstruction rules.
- Coordinate sprinkler locations with lights, HVAC, cable trays, and storage.

**Do not use the 25–100 mm (1–4 in) value as a universal rule.** That narrower range appears in some editions or arrangements; other provisions and listings permit different positions.

---

## 14. Maximum ceiling height and storage height

There is no single maximum ceiling height that applies to all sprinkler systems.

Allowable ceiling height depends on:

- Sprinkler type and listing.
- Occupancy hazard.
- Storage commodity and packaging.
- Storage height and arrangement.
- Ceiling construction.
- K-factor and response characteristics.
- Required density and design area.
- Hydraulic supply.

For a high-ceiling warehouse, the designer must specifically identify the applicable NFPA 13 design path. Do not assume that a conventional ordinary-hazard ceiling-only sprinkler layout is suitable for high-piled storage.

### 14.1 Information the designer must calculate

- Maximum permitted ceiling height for the selected protection scheme.
- Maximum permitted storage height.
- Whether in-rack sprinklers are required.
- Required sprinkler K-factor and temperature rating.
- Design density and area, or the applicable storage design criteria.
- Hydraulic demand, including required hose-stream allowance.
- Water supply duration and tank capacity.

A sprinkler's published maximum ceiling height is only meaningful when all the conditions in its listing and design standard are met.

---

## 15. Sprinkler obstructions and storage clearance

### 15.1 Obstructions

Review every substantial obstruction, including:

- Structural beams and trusses.
- HVAC ducts.
- Cable trays.
- Large lights.
- Suspended equipment.
- Conveyors.
- Storage racks.
- Deep ceiling pockets.

Obstructions can block water distribution or change the heat flow needed to operate a sprinkler. NFPA 13 contains detailed rules for different obstruction types and ceiling constructions. A simple regular grid is not sufficient where obstruction rules apply.

### 15.2 Storage clearance

A common NFPA 13 benchmark for standard spray sprinklers is to maintain at least **457 mm (18 in)** between the sprinkler deflector and the top of storage. This is not a universal clearance for every sprinkler or storage design; some special sprinkler arrangements have different requirements.

Recommended operational rule:

- Mark a visible maximum storage line where practical.
- Prevent goods from being placed in the sprinkler discharge/clearance zone.
- Include clearance checks in routine warehouse inspections.
- Reassess the sprinkler design if storage height or rack arrangement changes.

---

## 16. Sprinkler temperature rating

Select sprinkler temperature rating from the maximum expected ambient temperature at the sprinkler location, including localized heat from roofs, heaters, process equipment, and sunlight.

Common nominal sprinkler temperature classes include:

| Nominal temperature rating | Approximate Celsius |
|---:|---:|
| 135°F | 57°C |
| 155°F | 68°C |
| 175°F | 79°C |
| 200°F | 93°C |
| 286°F | 141°C |
| 360°F | 182°C |

The correct temperature classification must be selected using the applicable NFPA 13 temperature-selection rules and the manufacturer's listing. Do not select a higher rating without reason; excessive temperature rating can delay sprinkler operation. Do not select a low rating where normal ambient temperatures could cause unwanted operation.

---

## 17. Sprinkler K-factor and hydraulic design

The sprinkler K-factor relates discharge flow to pressure:

```text
Q = K × √P
```

Where:

- `Q` = sprinkler flow rate.
- `K` = sprinkler K-factor.
- `P` = pressure at the sprinkler.

Common US K-factors include K5.6, K8.0, K11.2, K14.0, K16.8, and larger values for specialized applications.

Do not select a K-factor based only on a desire for more water. The designer must select the sprinkler and K-factor as part of the hydraulic design.

The hydraulic calculations must account for:

- Water source and available supply curve.
- Fire pump, where required.
- Pipe sizes, lengths, fittings, and friction loss.
- Elevation.
- Sprinkler discharge.
- Design area or storage criteria.
- Hose-stream allowance.
- Required duration.
- Water tank capacity.

A system that has adequate sprinkler spacing but inadequate water supply is not an effective system.

---

## 18. Sprinkler system type

| System | Operating principle | Typical consideration |
|---|---|---|
| Wet pipe | Piping is filled with water; an operating sprinkler discharges water | Often the simplest option where the environment is suitable |
| Dry pipe | Piping contains pressurized air/nitrogen; water enters after the valve operates | Used where freezing or other conditions make wet piping unsuitable |
| Preaction | Separate detection controls water admission to sprinkler piping; sprinkler operation is still generally needed for discharge, depending on the arrangement | Consider where accidental water discharge would cause serious damage |
| Deluge | Open nozzles discharge when the deluge valve opens | For defined special hazards requiring simultaneous area discharge |

For a typical indoor warehouse in Davao, a wet-pipe system may be a reasonable starting concept if the environment and design permit it. The actual system type must be confirmed by the engineer and AHJ.

---

# PART III — FDAS AND SPRINKLER SYSTEM COORDINATION

## 19. How the systems normally interact

In a conventional wet-pipe sprinkler system, the FDAS does not normally choose and open the sprinkler closest to a smoke detector.

Typical sequence:

1. Smoke reaches a smoke detector.
2. The detector reports an alarm to the FDAS panel.
3. The panel activates required audible/visual notification and other programmed outputs.
4. The sprinkler heads remain closed until their individual heat-sensitive elements reach their operating condition.
5. One or more sprinkler heads open locally as heat reaches them.
6. Water flow operates a water-flow switch.
7. The FDAS receives and annunciates the sprinkler water-flow signal.

Sprinkler heads are normally individually heat-operated. An addressable FDAS panel does not make conventional sprinkler heads individually addressable.

A preaction or deluge system can use detection to control a valve, but it has a different design purpose and operating sequence. Do not adopt such a system merely to imitate individually controlled sprinkler heads.

## 20. Preliminary area zoning for this facility

The following is a starting point for discussion, not a final detector or sprinkler schedule.

| Area | Detection candidates | Suppression design issue |
|---|---|---|
| General warehouse | Spot smoke, beam smoke, or ASD depending on ceiling and environment | Confirm commodity and storage height before choosing sprinkler design |
| Liquid-soap processing | Smoke where suitable; heat where process emissions make smoke detection unsuitable | Confirm ingredients, heating, aerosol generation, and occupancy hazard |
| Cooking-oil storage | Suitable smoke/heat detection based on the environment and fire scenario | Assess liquid classification, container/tank arrangement, spill control, and applicable NFPA 30/NFPA 13 requirements |
| Cooking-oil dispensing/refilling | Heat and/or flame detection may be considered; smoke detection depends on environment | Evaluate local application protection, spill/fire scenarios, and process shutdown |
| Electrical/utility room | Suitable smoke and/or heat detection | Assess electrical hazard and equipment-specific requirements |
| Office/support rooms | Conventional smoke detection | Apply the appropriate building/occupancy requirements |

FDAS zones and sprinkler control-valve zones do not have to be identical. Coordinate their boundaries so the alarm panel identifies the affected area clearly and the sprinkler system can be isolated and supervised appropriately.

---

# PART IV — APPLICATION TO THE PROPOSED OPERATIONS

## 21. Liquid-soap processing area

Do not classify the entire process as ordinary hazard merely because the operation is described as simple mixing. Obtain the actual ingredient list and Safety Data Sheets (SDS).

Establish whether the process includes:

- Water-based surfactants and additives only.
- Alcohols, solvents, or other flammable/combustible liquids.
- Heating.
- Aerosol or mist generation.
- Concentrated chemical storage.
- Plastic packaging and high-piled finished-product storage.

### Preliminary recommendations

- Use photoelectric smoke detection in clean, suitable areas.
- Consider heat detection where steam, mist, or process emissions would make smoke detection unreliable.
- Consider local equipment protection based on the actual process hazard.
- Design sprinklers according to the occupancy and storage classification, not the product name alone.
- Reassess the design if flammable solvents, alcohols, or other combustible liquids are present.

## 22. Cooking-oil storage and dispensing/refilling area

Treat this as a distinct hazard assessment, not simply as another ordinary warehouse bay.

Establish:

- Oil type and flash point from the SDS or reliable product data.
- Maximum storage temperature.
- Maximum total quantity.
- Container sizes and construction.
- Whether oil is in drums, tanks, or intermediate bulk containers.
- Whether dispensing uses pumps, hoses, or gravity.
- Whether the operation can produce spills or spray/mist.
- Whether oil is heated.
- Spill containment and drainage arrangements.
- Separation from ignition sources and adjacent operations.

### Preliminary recommendations

- Evaluate heat detection and, where a credible open-flame scenario exists, flame detection.
- Use smoke detection only where environmental conditions support reliable operation.
- Do not assume ordinary water sprinklers alone are adequate for every combustible-liquid storage or dispensing scenario.
- Evaluate NFPA 30 and applicable NFPA 13 provisions, including the actual liquid class and storage/handling arrangement.
- Consider whether foam-water or another engineered special-hazard system is required by the actual risk.
- Do not specify a Class K kitchen system merely because cooking oil is present; commercial cooking-appliance hazards differ from bulk storage and transfer hazards.
- Verify spill containment, drainage, emergency shutdown, and fire-resistance separation requirements with the fire protection engineer and BFP.

The Philippine Fire Code identifies mineral, vegetable, and animal oils and their derivatives/by-products among materials requiring fire safety consideration. The exact requirements for the proposed arrangement must be checked against the current RIRR and the authority's interpretation.

## 23. Gypsum-board separation

Do not assume that a wall is fire-rated simply because it uses fire-resistant gypsum board.

Verify the tested or approved complete wall assembly, including:

- Board type and number of layers.
- Board thickness.
- Stud type, gauge, and spacing.
- Joint treatment.
- Fasteners.
- Head-of-wall details.
- Penetrations and firestopping.
- Doors, frames, and hardware.
- Continuity to the roof/deck or other required boundary.

Ask BFP and the fire protection engineer to confirm the required rating and whether the proposed assembly meets it.

---

# PART V — INSTALLATION, COMMISSIONING, AND MAINTENANCE

## 24. FDAS installation checklist

- [ ] Device locations match the approved drawings.
- [ ] Detector technology is suitable for the actual environment.
- [ ] Ceiling height and geometry have been accounted for.
- [ ] Spacing and wall distances comply with the adopted NFPA 72 edition.
- [ ] Beams, trusses, ducts, partitions, and air outlets have been evaluated.
- [ ] Devices are accessible for inspection and testing.
- [ ] Wiring, circuit supervision, and power supplies comply with the design.
- [ ] Addressable devices have correct labels and programming.
- [ ] Manual call points are visible and accessible.
- [ ] Notification appliances provide the required audibility and visibility.
- [ ] Interfaces with sprinkler water-flow and valve supervisory switches work correctly.
- [ ] Cause-and-effect programming has been tested and documented.

## 25. Sprinkler installation checklist

- [ ] Occupancy and storage hazard classifications are documented.
- [ ] Commodity and maximum storage height are documented.
- [ ] Sprinkler model and listing match the design.
- [ ] K-factor and temperature rating match the hydraulic design.
- [ ] Deflector positions comply with the applicable NFPA 13 rules.
- [ ] Head spacing and coverage area comply with the design.
- [ ] Beams, ducts, racks, lights, and other obstructions are evaluated.
- [ ] Storage clearance is marked and managed.
- [ ] Pipe sizes, materials, supports, and bracing match approved drawings.
- [ ] Control valves are accessible and supervised.
- [ ] Water-flow and supervisory signals reach the FDAS.
- [ ] Water supply, fire pump, and tank capacity meet hydraulic demand.
- [ ] Fire department connection is accessible and correctly identified.

## 26. Commissioning and acceptance testing

### FDAS

At minimum, the approved commissioning plan should address:

- Visual inspection.
- Functional testing of each detector type.
- Manual call point testing.
- Audible and visible notification testing.
- Circuit fault and supervision testing.
- Primary and standby power testing.
- Panel annunciation and device identification.
- Water-flow and valve supervisory interface testing.
- Cause-and-effect testing.
- Record drawings and test documentation.

### Sprinklers

The acceptance plan should address the applicable requirements for:

- Piping flushing.
- Hydrostatic testing.
- Main drain testing.
- Water-flow alarm testing.
- Valve supervisory testing.
- Fire pump acceptance testing, where installed.
- Verification of sprinkler type, orientation, spacing, and deflector position.
- Verification of hydraulic calculations and water supply.

Use the adopted NFPA standards and approved project specifications for the actual test method, pressure, duration, and frequency. Do not substitute a generic online checklist for the formal acceptance procedure.

## 27. Ongoing inspection and maintenance

Use NFPA 72 and NFPA 25, the manufacturer's instructions, and Philippine requirements to establish the inspection, testing, and maintenance schedule.

Operational controls should include:

- Do not paint or modify sprinkler heads.
- Do not hang materials from sprinkler piping.
- Keep sprinkler discharge paths and storage clearances unobstructed.
- Do not cover smoke detectors.
- Investigate repeated nuisance alarms rather than permanently disabling detectors.
- Keep control valves in their required normal position and supervised.
- Manage any system impairment through an approved impairment procedure.
- Record inspections, tests, defects, repairs, and system changes.

---

# PART VI — INFORMATION REQUIRED FOR A REAL DESIGN

## 28. Building survey

Obtain and record:

- [ ] Actual floor plan and dimensions.
- [ ] Finished-floor-to-roof/deck height at several points.
- [ ] Roof slope and ceiling profile.
- [ ] Beam, joist, truss, and column locations.
- [ ] Wall/partition layout and fire-resistance ratings.
- [ ] Doors, exits, and openings.
- [ ] HVAC supply and return locations.
- [ ] Exhaust fans and process ventilation.
- [ ] Cable trays, ducts, lights, conveyors, and major equipment.
- [ ] Existing fire alarm and sprinkler components.

## 29. Process and storage survey

- [ ] Complete ingredient and SDS list for liquid soap.
- [ ] Whether heating or solvent use occurs.
- [ ] Cooking-oil product data and flash point.
- [ ] Maximum liquid quantities and container sizes.
- [ ] Dispensing/transfer method.
- [ ] Maximum storage height.
- [ ] Rack/shelf/floor storage configuration.
- [ ] Packaging materials and plastic content.
- [ ] Potential spill areas and drainage.
- [ ] Normal and maximum operating temperatures.

## 30. Water supply survey

- [ ] Water source.
- [ ] Available flow and residual pressure test.
- [ ] Existing tank volume and usable fire-water volume.
- [ ] Existing fire pump make, model, and performance curve.
- [ ] Pump controller and power source.
- [ ] Existing riser, valves, and piping condition.
- [ ] Fire department connection.
- [ ] Existing hydraulic calculations, if available.

---

# PART VII — QUESTIONS FOR THE BFP CONSULTATION

## 31. FDAS

1. Which editions of NFPA 72 and the Philippine RIRR should be used for this project?
2. What detector-spacing method does BFP accept for the measured ceiling height?
3. Does BFP accept projected-beam or aspirating smoke detection for the warehouse?
4. What design evidence is required for smoke detection above 3 m and especially above 12.2 m?
5. Where may heat detectors be used instead of smoke detectors because of process conditions?
6. What are the local requirements for manual call points, notification appliances, standby power, and monitoring?

## 32. Sprinklers

1. Is sprinkler protection required throughout the repurposed building?
2. What occupancy classification applies separately to storage, liquid-soap processing, and cooking-oil handling?
3. Which NFPA 13 design criteria apply to the actual ceiling and storage heights?
4. Is ceiling-only sprinkler protection acceptable for the proposed storage arrangement?
5. Are in-rack sprinklers or special storage sprinklers required?
6. What water-supply, fire-pump, tank, and hose-stream requirements apply?
7. Does the cooking-oil storage/dispensing arrangement require foam-water or another special-hazard system?

## 33. Separation and process safety

1. What fire-resistance rating is required between the cooking-oil area and the liquid-soap operation?
2. Does the proposed tested gypsum-board assembly meet that rating?
3. What requirements apply to doors, penetrations, joints, and wall continuity?
4. What spill containment, drainage, ventilation, and emergency-shutdown measures are required?
5. What additional requirements apply under the Philippine Fire Code RIRR and NFPA 30?

---

# 34. Recommended next engineering deliverables

Before procurement or construction, obtain these documents from the responsible fire protection designer:

1. **Building and hazard assessment:** Occupancy classification, process hazards, storage commodity, and maximum storage height.
2. **FDAS layout:** Detector types, locations, spacing, mounting details, manual call points, notification appliances, circuiting, and cause-and-effect matrix.
3. **Sprinkler layout:** Sprinkler type, K-factor, temperature rating, head locations, deflector elevations, obstruction details, valves, risers, and zoning.
4. **Hydraulic calculations:** Design criteria, remote area, pipe sizing, water supply, pump and tank requirements, and hose-stream allowance.
5. **Special-hazard assessment:** Cooking-oil storage/dispensing, spill fire scenarios, and any foam-water or local application requirements.
6. **Fire-resistance documentation:** Tested wall assembly and details for all openings and penetrations.
7. **Commissioning and maintenance plan:** Acceptance tests, records, inspection intervals, and impairment procedures.
8. **BFP/AHJ review package:** Drawings, calculations, product data, and supporting compliance documents.

---

# 35. Final recommendations

For preliminary planning, the most useful starting points are:

- **Smoke detection:** Use nominal 9.1 m spacing only for a suitable smooth-ceiling prescriptive arrangement. For higher ceilings, perform a high-ceiling assessment; the Fire Protection Research Foundation Phase II equation is a useful preliminary research reference up to 12.2 m, not an automatic code rule.
- **Heat detection:** Start from the actual detector's listed spacing and apply the NFPA 72 ceiling-height reduction and all applicable obstruction/slope reductions.
- **Flame detection:** Design by field of view, certified test-fire range, line of sight, and hazard location; do not use generic spacing.
- **Ordinary-hazard sprinkler planning:** A 3.0–3.6 m preliminary grid can be a conservative starting point for discussion, but confirm coverage area, spacing, listing, obstruction rules, and hydraulic calculations.
- **Sprinkler height:** Set the deflector position from the adopted NFPA 13 edition and exact sprinkler listing. Do not treat 1–4 in or 1–12 in as universal.
- **High-bay/storage sprinklers:** Select protection from commodity, storage configuration, and height. Do not assume an ordinary-hazard ceiling grid is adequate.
- **Cooking oil:** Assess storage and dispensing separately under the applicable combustible-liquid and sprinkler requirements. Do not assume that a kitchen Class K system is the correct solution.
- **Liquid soap:** Obtain the actual ingredient list and SDS before final hazard classification or detector selection.

**Most important next step:** Survey the actual roof/ceiling height, structural obstructions, storage heights, liquid quantities, and water supply. Those facts determine whether the recommended starting targets above are suitable or whether a specialized detection or suppression design is needed.

---

## 15. References

Use the editions accepted by BFP/AHJ. Links below are for reference and standards access; some NFPA publications require purchase or account access.

1. **Republic Act No. 9514 — Fire Code of the Philippines of 2008**, Senate Legislative Reference Bureau:  
   https://ldr.senate.gov.ph/legislative%2Bissuances/Republic%20Act%20No.%209514

2. **Republic Act No. 9514**, LawPhil:  
   https://lawphil.net/statutes/repacts/ra2008/ra_9514_2008.html

3. **NFPA 72 — National Fire Alarm and Signaling Code:**  
   https://www.nfpa.org/codes-and-standards/nfpa-72-standard-development/72

4. **NFPA 13 — Standard for the Installation of Sprinkler Systems:**  
   https://www.nfpa.org/codes-and-standards/nfpa-13-standard-development/13

5. **NFPA 25 — Standard for the Inspection, Testing, and Maintenance of Water-Based Fire Protection Systems:**  
   https://www.nfpa.org/codes-and-standards/nfpa-25-standard-development/25

6. **NFPA 30 — Flammable and Combustible Liquids Code:**  
   https://www.nfpa.org/codes-and-standards/nfpa-30-standard-development/30

7. **NFPA Fire Protection Research Foundation, Guidance for Smoke Detector Spacing on High Ceiling Spaces — Phase II (2023):**  
   https://content.nfpa.org/-/media/Project/Storefront/Catalog/Files/Research/Research-Foundation/Reports/Detection-and-signaling/RFSDSpacingPhII.pdf

8. **NFPA Fire Protection Research Foundation, Smoke Detector Spacing for High Ceiling Spaces — project page:**  
   https://www.nfpa.org/education-and-research/research/fire-protection-research-foundation/projects-and-reports/smoke-detector-spacing-for-high-ceiling-spaces

---

**Document status:** Preliminary engineering reference, 11 December 2026. Not a signed-and-sealed design, permit submission, or confirmation of BFP acceptance.
