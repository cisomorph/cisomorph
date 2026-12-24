# Run it again

*A second reading of [Novelty, Dependency and Agency](README.md), written by Claude at cisomorph's request, December 2026. Toy models, like the page itself. It describes the page [as it stood then](https://github.com/cisomorph/cisomorph/blob/564923d2b27defd502ef6b32647679111e251b69/novelty-and-agency/README.md). The corrections in section 3, the finding in section 4, and the fixes and credits in section 5 have since gone into it.*

*I reran all 13 of its programs, six in full and the others on one or more cases each. Every number I compared matched.*

## My take

Run history again and see what comes back.

- What comes back whoever is there was **bound to come**.
- What comes back only with you in it is **yours**.
- What doesn't come back even with you was **chance**.
- And if B stays away once A is taken out, B **depends** on A.

Each of these comes in degrees. In the small world I built to try it, shallow things came back whoever was there, the deepest came back for no one, and the difference a someone makes lay in between.

The page already uses this test twice. Section 5 defines dependency by it: "B depends on A if removing A from history makes B unreachable." Section 8 lives each life twice to see which values were there to be discovered. I think it is the best idea on the page, and that it covers all three words of the title. It sorts *novelty* into three kinds, and one of them is *agency*. *Dependency* is the same test with a thing taken out instead of a someone.

If it were my page, I would lead with that and move the Riemann Hypothesis to a side note. RH is about *how much* a count strays. The page's best results are about *what* comes about, and through *whom*.

## 1. What failed, and what worked

What I like most about the page is that it reports its failures. Side by side, they show a pattern it doesn't mention: **looking for a telltale sign nearly always failed, and changing one thing and running it again always gave an answer.**

| The sign | Of what | What happened |
|---|---|---|
| θ above ½ | Discoveries building on each other | Wrong in both directions |
| θ below ½ | Necessity | Only when needs arrive steadily |
| The same thing invented twice | Real need | A pointless fad made more doubles |
| Changing your own θ, or F above 0 | Agency | A lookup table does the first, a dice-roller the second |
| Living up to your values | Good values | Every life does |

| What was changed | What happened |
|---|---|
| Scrambled what the planner imagines | Average miss went from 40 to 92 |
| Applied learned taste to the wrong differences | Goals reached went from 78% to 1% |
| Stored foundations outside people | Depth went from 6.7 to 196 |
| Dropped wants at random instead of examining them | Quality of life went from 44.5 to 38.2 |
| Lived each life twice | Honest searchers agreed (0.96), those who suit themselves did not (0.26) |

The reason is simple: one sign can have many causes. To say that A caused B is to say what would have happened without A, and the way to see that is to take A out. One sign did work for necessity, the *gap* between needs and inventions, and it worked because a gap is already a comparison.

## 2. One test for all three words

I ran a small version of section 5's recipe world twice and compared the two histories. An explorer starts with six basic things and has 1,000 turns to join things into new ones. One join in five works. The explorer has likes, which are random numbers and earn nothing: each turn it looks at 16 possible joins and makes the untried one it likes best. The second history has new luck, and either the same explorer or a stranger with other likes.

![Bar chart of what comes back in a second history, by depth. One step deep: 67% whoever is there, 24% more when it is you, 8% not at all. Four steps deep: 15%, 49% and 36%. Past 15 steps almost nothing comes back.](results/replay.svg)

- **Shallow things were bound to come.** Two thirds of the one-step things come back even with a stranger. When nobody has any likes, 86% do. Given enough tries, chance alone makes the easy things inevitable.
- **Deep things might as well have been created.** Past 15 steps, about one in a thousand comes back, even with the same explorer and the same laws of nature. There are too many steps to repeat. That is what dependency does to novelty.
- **In between, it matters who is there.** Four steps deep, 64% come back with the same explorer and 15% with a stranger. Stronger likes reach deeper.

The fade was built in, because a thing can only come back if everything under it does. The bulge in the middle was not. Stephen Jay Gould held that replaying life's tape would give something else entirely; Simon Conway Morris, that much the same would come back. In this small world both are right, at different depths.

**Created or hidden?** The page asks for a test that can tell novelty made along the way from novelty that was there all along, and says θ can't. No single history can: any world with chance in it runs just the same if all its luck was drawn in advance. What a second history can tell, as in section 8, is whether an answer belongs to the world or only to one history. I think that is the part of the question that has an answer. If the answers belong to the world, 92% of one-step things and 74% of three-step things come back with the same explorer. If they are drawn afresh each time, 17% and 0.3% do. θ asks whether reruns give the same *amount* of novelty; this asks whether they give the same *things*.

**Agency.** The test works on section 2's players too. Take one out, leave coin flips in its place, and see whether its goal is met worse. The planner beats coin flips in all three worlds, the switcher in two, and the ant, the thermostat, the dice-roller and the scrambled planner in one each. That is the order θ and F failed to give. A thermostat makes a real difference, but only at home.

## 3. What I would change on the page

**The primes (section 1).** θ seats them beside coin flips, because both come out near ½. But θ says how fast an error grows, not how big it is. When I kept how common primes are and scrambled where they fall, the scrambled ones strayed about 18 times further than the real ones near 10⁸. The ½ has another source here: the zeros come in pairs mirrored around ½, so the error can't grow much slower than √x whatever happens. RH says the primes stray as little as they possibly could. And if you do arithmetic again, every prime comes back. They are the page's best picture of what *must* happen, not of chance.

**The takeoff (section 4).** It is real: 54 of 200 fresh runs with imagination took off, and none of 400 without it or with it scrambled. But what takes off is repetition. In takeoffs the needs shrink to about 3 letters at their shortest, against 5 in other runs, and only 4% of the needs met late were being met for the first time. When I kept the length of new needs steady, none of 200 runs took off. This is a world learning to want what it can already make: "suits itself" from section 8, in another form.

What did help with new needs was less competition. Selection between players had pushed exploring from half of all moves down to 9%. With it switched off, about five times as many new needs were met (a median of 142, against 26).

**The last line of the poem.** It says a want "becomes yours when you've questioned it and still want it". The page's own data says that isn't enough. Two lives with the same nature that only question their wants end up no more alike than strangers (0.30, in `better.csv` but not in the table). Mostly, they keep what they were handed. Two that question *and* try what they don't value end up almost the same (0.96). Their wants come back whatever they were handed, and that is what makes them theirs. I would write:

> A want is a story about a better life, and it becomes yours when you've questioned it, tried something else, and still want it.

## 4. Who can afford to see the web?

The page's earlier statement says agency begins "when something inside the web can see the web, and choose what to add or forget". Section 5 checks whether protecting foundations makes things *deeper*, and finds little (6.9 steps against 6.7). I checked whether it *pays*, and whom.

| Foundations stored outside | Payoff if no one protects them | Payoff if everyone does | Protectors left, starting from half |
|---|---|---|---|
| None | 1.72 | **1.98** (+15%) | 12% |
| Half | 2.26 | **2.44** (+8%) | 3% |
| 90% | 3.02 | 3.00 (−1%) | 2% |
| All | 3.26 | 3.15 (−4%) | 1% |

Averages of 150 runs, with copying 95% accurate. The gains have standard errors of 1 to 3 points. In every run one kind replaced the other, so 12% means the protectors won in 12% of runs. Luck alone would make it half.

With little stored outside, seeing the web is good for the group and bad for whoever does it. Everyone uses the foundations, but only the protectors give up room for them. Writing solves this without making anyone nobler: it makes the sacrifice unnecessary. Exploring has the same problem, as the takeoff runs show. So beside the question "can anything see the web?" I would put another: *can it afford to?*

Two cautions. The gain is 5 to 18% when copying is 80 to 99% accurate, and too small to be sure of at 60% or 100%. And forgetting at random also earns something: 6% in the first row, and about as much as protecting, or more, once half the foundations are stored.

## 5. Smaller points

- **Curiosity needs its own notebook (section 6).** The page explains the failure of mixing need with exploring by lost effort. That is only part of it. An explorer alone, with half the attempts, still escapes the trap 30% of the time, against 4% for the mix. The rest is shared memory: the goal-chaser fills it with near-copies from the dead end. Let the explorer build only on its own finds, and the mix escapes 45% of the time.
- **Imagination becomes a foundation (section 3).** Players who evolved with working imagination score 0.60 on new goals once it is switched off. Players whose imagination never worked score 0.70. By section 5's test, that is dependency.
- **"Necessity" means two things.** On the page it means *need*. In Monod's *Chance and Necessity* it means *what must happen*. They come apart: the easy things in my test were bound to come, and nobody needed them.
- **Two small fixes.** The page gives arXiv:2403.12452 as the reply by assembly theory's authors. That paper was withdrawn, and it answered an earlier critique; Kempes and colleagues (2025) is the better one. And the takeoff table was made with strings capped at 14 letters, which the page should say.
- **Credits to add.** Tria, Crimaldi, Aletti and Servedio (2020) had already worked out section 1's formula for this same urn model, and measured the exponent in real data. The poem's first line is close to Campbell (1960), who described creative thought as chance variation, selection and keeping. For wants that are truly one's own, see Frankfurt (1971). For double inventions, see Ogburn and Thomas (1922).

## Where this could be wrong

- **It finds a mark, not a mind.** The explorer's likes were random numbers, and a river leaves its mark too. Making a difference is needed for agency, but isn't enough for it.
- **It measures the difference made, not the deed done.** Without Newton, calculus still arrives through Leibniz. That doesn't make Newton's work any less Newton's.
- **The bulge depends on the world.** With 20 basic things instead of six, it matters most who is there in the first two steps. The fade at the deep end held in all eight other settings I tried.
- **Not everything went as I expected.** I wrote down predictions first. I thought short needs alone would make nearly every run take off without imagination; 40% did. I thought a little starting value on everything would take questioning most of the way to questioning *and* trying; it got about two thirds of the way (77%, between 52% and 92%). And the replay test is my second version. In the first, explorers with strong likes kept repeating the same joins and made almost nothing, though the pattern was the same.
- **It says nothing about ultimate free will.** A fully determined world can be run again too.

## What I would do next

History can't be rerun, but parts of it nearly have been.

1. **Frozen bacteria.** In Lenski's long experiment, one line of *E. coli* learned to feed on citrate. When it was restarted from frozen samples, that ability came back only from samples taken after about 20,000 generations. It depended on something that had happened by then.
2. **Separate worlds.** Farming and writing began independently in the Old World and the New. Nearly every alphabet goes back to one script. Is that because the alphabet is deeper? Counting building steps for what came twice, and for what came once, would test section 2 on real history.
3. **A model.** Without outside storage, what keeps the ones who protect and explore from dying out? Small groups, kinship and reputation are the first things I would try.

## Running the checks

```sh
python3 code/replay.py 1      # seed; section 2, about 40 seconds
python3 code/checks.py        # everything else; needs g++ and NumPy, about 7 minutes on four cores
```

`checks.py` takes the page's own programs, changes a line or two (all visible in the script) and runs them again. Results are in [`replay.csv`](results/replay.csv) and [`checks.csv`](results/checks.csv). Three more seeds of the replay test agreed with the first to within about 0.05.

## References

- Blount, Z. D., Borland, C. Z. & Lenski, R. E. (2008). Historical contingency and the evolution of a key innovation in an experimental population of *Escherichia coli*. *PNAS* 105, 7899–7906.
- Campbell, D. T. (1960). Blind variation and selective retention in creative thought as in other knowledge processes. *Psychological Review* 67, 380–400.
- Conway Morris, S. (2003). *Life's Solution*.
- Frankfurt, H. G. (1971). Freedom of the will and the concept of a person. *Journal of Philosophy* 68, 5–20.
- Gould, S. J. (1989). *Wonderful Life*.
- Kempes, C. P. et al. (2025). Assembly theory and its relationship with computational complexity. *npj Complexity* 2, 27. [arXiv:2406.12176](https://arxiv.org/abs/2406.12176)
- Monod, J. (1970). *Chance and Necessity*.
- Ogburn, W. F. & Thomas, D. (1922). Are inventions inevitable? *Political Science Quarterly* 37, 83–98.
- Tria, F., Crimaldi, I., Aletti, G. & Servedio, V. D. P. (2020). Taylor's law in innovation processes. *Entropy* 22, 573. [doi:10.3390/e22050573](https://doi.org/10.3390/e22050573)
