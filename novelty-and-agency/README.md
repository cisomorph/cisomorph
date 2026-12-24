# Novelty, Dependency and Agency

*Working notes, December 2026. Toy models, not established science. The central idea is by cisomorph; the simulations and drafting were done with Claude Code.*

*A second reading by Claude, with reruns and new tests: [Run it again](run-it-again.md).*

*What earlier research says about each claim: [Literature review](literature-review.md).*

## The idea

> Chance offers. Necessity steers. Copying remembers.\
> Curiosity explores, and experience teaches it what to ignore.\
> Contradiction keeps it honest.\
> A want is a story about a better life, and it becomes yours when you've questioned it, tried something else, and still want it.

It grew from this earlier statement, which still describes the larger picture:

> Accidents create novelty. Copying spreads it (memes). Dependency deepens it (the apple pie). Agency begins when something inside the web can see the web, and choose what to add or forget.

The apple pie is Carl Sagan's: to make one from scratch, you must first invent the universe. Every invention rests on earlier inventions.

*Chance offers. Necessity steers. Copying remembers* is close to Campbell (1960), who described creative thought as blind variation, selection and retention.

## Summary in plain language

**The question.** New things keep appearing in the world: living forms, tools, words, ideas. Can their arrival be understood, and is there room in that picture for minds that steer themselves?

**The approach.** Each part of the idea was turned into a small computer world with simple players, along with cases meant to break it. Several predictions failed. Those failures are reported beside the successes, because they changed the idea.

**What the models suggest**

- **Chance leaves a fingerprint.** When accidents simply average out, a system strays from expectation at about the square root of its size. The Riemann Hypothesis says something of the same form about the primes, though they show what *must* happen, not chance: scattered at random, they would stray much further. When copying is strong, early accidents become lasting history instead. *(Section 1)*
- **Necessity follows need.** Needed inventions take on the rhythm of the needs behind them, whether steady, random or runaway. *(Section 1)*
- **Imagination pays when the world keeps changing.** It spread by selection in worlds full of novelty, and mostly did not in familiar ones. *(Sections 2–4)*
- **Depth needs memory outside any one mind.** Inventions built on inventions only went deep when the foundations were kept somewhere safer than people's heads, as writing does. Then it also became useful to let go of them. *(Section 5)*
- **Exploring wins when the obvious path is wrong**, but only with a sense of what matters. That sense can be learned from experience, by ruling out the differences that make no difference. *(Section 6)*
- **An open mind has to go looking.** Waiting for contradictions works well until a better way appears without anything going wrong. A little deliberate searching fixes that. *(Section 6)*
- **Wants are worth questioning, but not endlessly.** Questioning protected players from planted stories. Too much of it was worse than none. *(Section 7)*
- **Living up to your values does not show they are good ones.** Better values were found by questioning them *and* trying things not yet valued. But when living shapes who you are, valuing the life you have can come true. *(Section 8)*

**What this does not show**

- It does not prove free will. In the last test players could change what "better" meant, but the rule for changing it was still given to them.
- It does not show that the Riemann Hypothesis causes anything. The link is a shared mathematical form.
- Several of the main effects were already known to researchers, and are credited where they appear.
- Success in a toy model shows that an idea *can* work, not that the world works that way.

## Where each piece fits

| Piece | Its role here |
|---|---|
| **Riemann Hypothesis (RH)** | Novelty, and possibly emergence: a model for how large the *collective* surprise of individually unpredictable things can be, and a baseline that emergence may depart from |
| **Memes** (Dawkins) | Spread: how widely something is copied |
| **Assembly theory** (Walker, Cronin and colleagues) | Depth and spread together: steps to build × copies made |
| **Emergence** | Here, what happens when memory lets early accidents shape everything after |
| **Exploring and taste** | Finding what nobody was looking for, and telling which differences matter |
| **Wanting** | Imagining a better life, as opposed to needing something that is missing |
| **Agency** | Seeing the web from inside, and changing it on purpose |

RH is not used to explain dependency, agency or free will. Its link to emergence is open (see section 1).

## 1. Novelty, emergence, and what RH contributes

Primes are a natural picture of novelty. Each one is irreducible: it cannot be made by multiplying smaller numbers. They are hard to anticipate one at a time, yet closely regulated as a group. Kauffman and Sabelli (2007) had already written that "The generation of primes epitomizes the causal creation of novelty."

RH is a statement about that regulation. It is equivalent to saying that the error in the standard estimate of how many primes lie below x grows no faster than about √x, up to a logarithmic factor. √ is also how fast chance fluctuations typically grow when many independent events add up.

So RH suggests a question to ask about novelty in general:

> Each new thing may be unpredictable. Is there still a law for how far novelty *as a whole* strays from expectation?

Write the typical deviation after n steps as n^θ. `surprise.py` measured θ for random walks with different strengths of memory, and for the primes up to 10⁸:

| System | θ measured | Theory |
|---|---|---|
| Pure chance | 0.490 | 0.50 |
| Weak memory (0.4) | 0.516 | 0.50 |
| Strong memory (0.6) | 0.621 | 0.60 |
| Stronger memory (0.9) | 0.900 | 0.90 |
| Primes, error in ψ(x) | 0.498 | 0.50 if RH is true (see below) |

For the memory walks, ½ is a real dividing line: below it, chance washes out the past; above it, early accidents get locked in (Schütz & Trimper 2004). The ½ line is older than these models. Hurst (1951) found exponents of about 0.72 in river levels and other long records, where independent years would give ½. (His method was later found to be flawed.) Mandelbrot and Wallis (1968) explained the finding by long memory, and Bhattacharya and colleagues (1983) showed that a slow hidden trend gives the same sign with no long memory at all.

**In symbols.** Each step of a memory walk is +1 or −1, where $`S_n`$ is the total so far and $`a`$ is the strength of memory:

```math
P(\text{next step} = +1) = \tfrac12\left(1 + a\,\frac{S_n}{n}\right), \qquad \text{typical size of } S_n \sim n^{\theta}, \qquad \theta = \max\left(\tfrac12,\ a\right)
```

In words: the more the past leaned one way, the more the next step leans that way too. Below $`a = \tfrac12`$ that pull is too weak to matter in the long run. (Exactly at ½ there is an extra logarithm.)

**Is RH true?** Probably. On 20 November 2026 Levent Alpöge, a mathematician at Anthropic, released a proof found while working with Claude. A computer has checked every step, and the groups behind the checking software [certified it](https://leanprover-community.github.io/blog/posts/riemann-hypothesis/) the next day. By late December the Clay Institute [had not awarded its prize](https://www.claymath.org/news/millennium-prize-problems-update-2/), and mathematicians were still working out *why* the proof works ([more in the review](literature-review.md#the-news-about-the-riemann-hypothesis)). Nothing on this page depends on it. Anthropic makes Claude, which also helped to write this page.

**Why emergence belongs here**

That dividing line is where this kind of emergence begins. Below it, the whole behaves like a crowd of independent parts. Above it, the parts are bound together by their shared history, and a lasting pattern appears that no single step contains.

The error in counting primes can be written as a sum of terms of size x^ρ, and RH says every ρ that matters has real part exactly ½. The memory walks have a growth term of the same shape, n^a. Read this way, RH says the primes sit *on* the line: they show no lasting drift stronger than chance would allow. Emergence, in this sense, is what lies beyond it.

**In symbols.** Counting primes with the standard weighted count $`\psi(x)`$, the exact error is a sum over the zeros $`s_k = \beta_k + i\gamma_k`$ of the zeta function:

```math
\psi(x) = x - \sum_k \frac{x^{s_k}}{s_k} - (\text{small terms}), \qquad \left|x^{s_k}\right| = x^{\beta_k}, \qquad \text{RH: every } \beta_k = \tfrac12
```

In words: $`x`$ is the smooth prediction, and each zero adds a wave. RH says no wave grows faster than $`\sqrt{x}`$.

This covers emergence through memory and reinforcement, such as ant trails. It does not cover every kind: the self-correcting system in section 2 is also organised, and its θ is near 0, *below* the line. So the more general suggestion is that ½ marks the point where accidents average out: above it they are amplified, below it they are corrected. It does not mark independence, as the test below shows.

**What this does and does not show**

- It is a shared mathematical form, not a shared cause. Primes are completely determined; the walks are random.
- θ says how fast an error grows, not how big it is. Primes kept just as common, but scattered at random, stray about 18 times further than the real ones near 10⁸ (`checks.py primes`).
- The primes have their own reason for sitting near ½. Every zero with β below ½ has a mirror image above ½, so the error cannot grow much slower than √x. RH says it grows no faster, which means the primes stray as little as they can. They are a picture of what *must* happen, not of chance.
- A θ near ½ is common wherever independent events add up, so finding it elsewhere is not evidence of a link to RH.
- A calculation up to 10⁸ is not evidence for RH, which concerns all x.

### The test: does new novelty fluctuate like chance?

Tria, Loreto and Servedio (2018) had already studied nearly this question. They compare the spread in the number of new things with its average, spread ~ mean^θ. They report ½ for several models where one discovery does not help cause another, and 1 for their "triggering" model when copying outpaces new possibilities. They also cite an exponent close to 1 for real texts. So that basic pattern is **their result, not ours**.

`novelty.cpp` reproduces it and adds cases meant to break the idea:

| World | Do discoveries build on each other? | θ |
|---|---|---|
| Constant rate | No | 0.50 |
| Same average pace as the slow triggering world | No | 0.51 |
| Possibilities expand, but not because of discoveries | No | 0.64, falling very slowly to ½ (exact calculation) |
| Triggering, copying outpaces new possibilities | Yes | **1.00** |
| Triggering, new possibilities somewhat faster | Yes | **0.72** (long-run 0.67) |
| Triggering, new possibilities much faster | Yes | 0.51 |
| Recipes: inventions made from earlier inventions | Yes | 0.47 |
| Hidden differences between histories | No | **1.00** |

**The simple prediction failed.** "Building on each other moves θ off ½" is wrong in both directions:

- Discoveries can build on each other and still give ½ (recipes, very fast triggering).
- Independent discoveries can give 1, if each history has its own hidden rate.

**What θ does detect** is whether *early luck keeps mattering*. In the recipe world every invention rests on earlier ones, but a lucky start does not change the later pace, so chance averages out. In the slow triggering world a lucky start raises the pace for good.

**The ½ line is there, though.** In the triggering world, let ρ be how strongly each draw is copied and ν how many possibilities each new thing opens, less one. For ν > ρ, linearising the urn gives

> θ = max(½, ρ/ν)

and for ν < ρ, θ = 1. Exact calculation (`crossover.cpp`) and long-range extrapolation (`far.py`) agree:

| ν (ρ = 4) | 2 | 5 | 6 | 8 | 12 | 20 |
|---|---|---|---|---|---|---|
| θ at 100,000 steps | 1.00 | 0.84 | 0.73 | 0.56 | 0.50 | 0.50 |
| Long-run formula | 1 | 0.80 | 0.67 | 0.50 | 0.50 | 0.50 |

So early accidents leave a lasting mark when copying is more than half as strong as the opening of new possibilities, and are washed out when it is less. This is standard behaviour for urn models, not a new theorem. It has the same form as RH: an error made of power-law terms, and a question of whether any exponent exceeds ½. Tria, Crimaldi, Aletti and Servedio (2020) had already worked out the same formula for this model, and shown that hidden differences between histories can raise θ to 1.

**In symbols.** After $`n`$ draws with $`D`$ distinct things found so far, the chance that the next one is new is

```math
P(\text{new}) = \frac{N_0 + \nu D}{N_0 + (\nu+1)D + \rho n}, \qquad \text{spread of } D \sim (\text{mean of } D)^{\theta}
```

In words: every find adds $`\nu`$ to the possibilities on top (opening the new), while every draw adds $`\rho`$ copies to the bottom (copying the old). Here $`N_0`$ is the number of possibilities at the start.

**A limit that matters for the philosophy.** One version of the triggering model, the Poisson–Dirichlet process, gives sequences whose probability does not depend on order. By de Finetti's theorem, such a process is mathematically identical to one where each history draws *independently* from its own hidden list, fixed at the start. In that case, no amount of data from the sequence can tell "the new was created along the way" from "the new was there all along, unseen". The primes are the extreme example of the second kind.

### Created or discovered, needed or stumbled upon

The working view here is that new ideas can be both created, through necessity, and discovered, through chance. That joins two separate questions, which can mix in all four ways:

| | Led by need | Led by chance |
|---|---|---|
| **Discovered** (already there) | Neptune: astronomers calculated where to look | Penicillin's effect: mould landed in a dish |
| **Created** (nowhere before) | The telephone | The Post-it's glue, which found its use later |

RH is not a cause of discovery in this picture. ½ is what it looks like when accidents average out.

**The test.** In `necessity.cpp`, needed and unneeded inventions share one world and are equally easy per attempt. The prediction was that necessity steadies invention (θ below ½) while unneeded inventions scatter like chance (θ = ½).

| World | θ, needed | θ, unneeded | Invented twice independently |
|---|---|---|---|
| Needs arrive steadily, pressure builds until met | **0.00** | 0.48 | 38% of needed |
| Needs arrive at random, pressure builds until met | **0.50** | 0.50 | 38% of needed |
| Needs arrive at random, pressure ignored | 0.52 | 0.51 | 1% |
| Need is only a constant extra push | 0.48 | 0.50 | 1% |
| Each invention breeds new needs, effort grows to match | **1.00** | – | not measured |
| A fad: everyone chases one unneeded thing | – | 0.50 | **65%** |

Standard errors are 0.02 or less. "Invented twice" means a second, independent invention within the 10 ticks before news spreads.

**The prediction held only for steady needs.** The fuller result is that necessity does not have a θ of its own: *needed inventions take on the rhythm of the needs*. Steady needs give steady invention, random needs give random invention, and needs bred by inventions give runaway history.

What does mark necessity is the **gap** between needs and inventions. With random needs and building pressure, the count of inventions varied by about 153 between histories, but the gap varied by only about 3, and did not grow with time. When the same pressure was ignored, the gap's spread grew from 58 to 190. So necessity shows up as invention *tracking* need, and can only be seen if the needs are recorded too. Schmookler (1966) had already argued from patent records that invention follows demand.

**In symbols.** Where pressure builds, with $`B`$ the backlog of unmet needs, each searcher works on a need with probability

```math
P(\text{work on a need}) = \min\left(1,\ \frac{B}{20}\right), \qquad B = \text{needs so far} - \text{inventions so far}
```

In words: a bigger gap draws more effort, which closes the gap. That is why inventions follow needs. Where pressure is ignored, this probability is fixed at ½.

**Double inventions are not evidence of need.** Cases such as Newton and Leibniz, or Bell and Gray, are often read that way. Ogburn and Thomas (1922) listed 148 of them. Simonton (1979) studied 579 and found that chance explains them best. Here a pointless fad produced more doubles than real need did. Doubles show that attention was concentrated, not why.

When inventions breed needs but effort is limited, needs outrun invention and the backlog grows. θ was 0.21 over 100,000 ticks and 0.42 over 1,000,000, apparently heading for ½ as invention settles at the fastest pace effort allows.

These outcomes follow from whether effort responds to unmet need, which was set by hand. The needs were also supplied, not felt by the players.

## 2. What marks an agent?

`players.py` compared an ant (memory only), a thermostat (fixed correction), a switcher (fixed lookup table), a dice-roller (random private goals) and a planner (imagines outcomes, then picks). The NEW world had a goal none of the others had a response for.

| Player | θ, HOME → FAR | F (bits) | Average miss in NEW |
|---|---|---|---|
| Ant | 0.9 → 0.9 | 0 | 449 |
| Thermostat | 0 → 0 | 0 | 98 |
| Switcher | 0 → 0.9 | 0 | 98 or 451, by default rule |
| Dice-roller | −0.3 → −0.3 | 0.06 | 92 |
| Planner | 0.06 → 0.9 | 0 | **40** |
| Planner, scrambled imagination | −0.3 → −0.3 | 0.05 | 92 |

F was a proposed measure of agency: how much an imagined future tells you about an action once the present situation is known.

**In symbols.** With action $`A`$, imagined future $`Z`$ and present situation $`S`$:

```math
F = I(A; Z \mid S) = \sum_{s} P(s) \sum_{a,z} P(a,z \mid s)\, \log_2 \frac{P(a,z \mid s)}{P(a \mid s)\,P(z \mid s)}
```

In words: how many bits the imagined future adds about the action, once the situation is known. If good reasoning always turns the same situation into the same choice, nothing is left to add, and $`F = 0`$.

**Two proposals failed here.**

- *Agency is changing your own θ.* A two-line lookup table can do that.
- *Agency is F > 0.* The dice-roller scored and the planner did not. Good reasons make choices predictable, so F rewards arbitrariness.

What did separate the planner was **coping with real novelty**.

## 3. Does imagination evolve?

In `evolve.py`, populations started with no imagination and a random picture of the world, and imagining cost energy. Averages over 12 evolutions:

| World | Using imagination | Score on new goals | Same players, imagination off |
|---|---|---|---|
| Always the same | 27% | 0.53 | 0.52 |
| 4 goals, repeating | 44% | 0.59 | 0.56 |
| **Always new** | **92%** | **0.77** | **0.60** |
| Always new, imagination scrambled | 20% | 0.70 | 0.70 |
| Always the same, imagining free | 97% | 0.56 | 0.52 |

Novelty made imagination pay, and made it accurate. Results varied: use ranged from 23% to 100% across the always-new histories, and from 5% to 95% across the unchanging ones.

**In symbols.** For each possible rule $`r`$, a player that imagines $`M`$ endings scores

```math
\text{score}(r) = \text{reflex}(r) + w\cdot\frac{1}{M}\sum_{m=1}^{M} \text{payoff}\left(\text{imagined ending}_{r,m}\right), \qquad \text{fitness} = \text{average payoff} - 0.005\,M
```

In words: habit, plus how well things turn out in the mind, minus the cost of thinking. The trust $`w`$, the amount $`M`$ and the accuracy of the imagined endings all evolved.

## 4. Do novelty and imagination feed each other?

In `loop.cpp`, players joined strings into new strings, and needs that were met were replaced by ones made from pieces of existing inventions. "Takeoff" means more than 300 needs met in the last 300 generations. It was noticed in a first batch (3 of 12 runs, against 0 of 24 controls), then tested on fresh runs, with strings capped at 14 letters instead of 24:

| Self-made needs | Takeoffs |
|---|---|
| **With imagination** | **11 of 40** |
| No imagination | 0 of 40 |
| Scrambled imagination | 0 of 40 |

One-sided Fisher p ≈ 2 × 10⁻⁶ against the two controls combined.

The loop is real in this model but did not usually bring depth. In 8 of the 11 takeoffs, inventions averaged about 1.5–3.3 building steps, against about 5 in the runs without takeoff: a lot of spread, little depth.

**What takes off is mostly repetition.** The takeoff itself held up in 200 more runs of each kind: 54 took off with imagination, and none without it or with it scrambled. But in those 54 the needs shrank to about 3 letters at their shortest, against 5 without imagination, and only 4% of the needs met late were being met for the first time. When new needs were kept at a steady length, none of 200 runs took off. This world mostly learned to want what it could already make (`checks.py takeoff`).

Walker's assembly measure, A = Σ e^(aᵢ)(nᵢ − 1)/N_T, was calculated with exact assembly indices. It did not track agency: it fell to about 7 in the largest takeoff. It was also higher with selection between players switched off (median 589 against 219). That is not a fair test of the theory, because players still kept their own best inventions, so some selection remained.

**In symbols.** Walker's assembly measure, for $`N`$ kinds of object:

```math
A = \sum_{i=1}^{N} e^{a_i}\,\frac{n_i - 1}{N_T}
```

Here $`a_i`$ is the fewest joining steps needed to build object $`i`$, $`n_i`$ is how many copies exist, and $`N_T`$ is the total number of objects. In words: depth counts exponentially, but only for things that have been copied. A single copy contributes nothing.

## 5. Dependency, storage and forgetting

**Dependency test:** B depends on A if removing A from history makes B unreachable. Coming later is not enough.

In `web.cpp`, every invention is a recipe made from two earlier things, and works only while all its foundations survive. Depth is the number of distinct building steps. It earns no bonus. Arthur and Polak (2006) had already grown technologies out of earlier ones in a computer model, and found that complicated ones appeared only after simpler ones.

**In symbols.** For an invention $`T`$ made from $`x`$ and $`y`$:

```math
\text{anc}(T) = \text{anc}(x)\cup\text{anc}(y)\cup\{T\}, \qquad \text{depth}(T) = |\text{anc}(T)|
```

```math
T \text{ works} \iff \text{every } f \in \text{anc}(T) \text{ is known by someone or stored outside}
```

In words: anc is everything the invention rests on, itself included. Losing one foundation breaks everything above it, so the deeper something is, the more ways it can fail.

**A failed prediction.** Reliable copying was expected to unlock depth. Raising accuracy from 60% to 100% left depth between about 5 and 7.

Others disagree. Lewis and Laland (2012), also using a model, called accurate copying "the key" to culture that builds up. Experiments with people point both ways. In one, people who could only look at earlier baskets improved on them as much as people who were taught, while copying them less closely (Zwirner and Thornton 2015).

What did change depth (players who drop whatever pays least):

| Change | Mean depth |
|---|---|
| Memory per person, 4 → 8 → 16 → 32 | 5.8 → 6.7 → 6.1 → 5.8 |
| Population, 50 → 200 → 800 | 3.3 → 6.7 → 11.8 |
| Foundations stored outside people, 0 → 50 → 80 → 90 → 100% | 6.7 → 11.8 → 43 → 84 → 196 |

With nothing stored outside, doubling the time changed nothing (6.7 → 6.5). With everything stored outside, depth kept climbing (196 → 530).

DNA, speech, writing and computing can all be read as storage of this kind. This is close to Maynard Smith and Szathmáry's argument that major evolutionary transitions changed how information is stored and transmitted. Donald (1991) saw storing knowledge outside the head as the third great step in the making of the human mind. The population result echoes Henrich (2004), whose model is disputed.

**Choosing what to forget:**

| | Protects foundations | Lets go |
|---|---|---|
| Nothing stored outside | 6.9 | 6.7 |
| Everything stored outside | 34.8 | **196** |

Once foundations are safe elsewhere, holding on to them takes up room needed for new things.

**Who pays for protecting.** With nothing stored outside, protecting hardly changed depth, but it did change payoff. Groups were run with everyone protecting foundations, with no one doing so, and half and half, where children keep their parent's way:

| Foundations stored outside | Gain in payoff if everyone protects | Half and half: runs where the protectors died out |
|---|---|---|
| None | **+15%** | 88% |
| Half | **+8%** | 97% |
| 90% | −1% | 98% |
| All | −4% | 99% |

Averages of 150 runs, with copying 95% accurate. The gains have standard errors of 1 to 3 points. By luck alone, the protectors would die out in half the runs.

With little stored outside, protecting helped the group and cost whoever did it: everyone uses the foundations, but only the protectors give up room for them. This is a version of the free-rider problem, which Mesoudi and colleagues (2025) have modelled for shared knowledge. So seeing the web was not enough here, because those who acted on it were replaced by those who did not. Outside storage did not save the protectors. It made them unnecessary.

Two cautions. With nothing stored, the gain was 5 to 18% when copying was 80 to 99% accurate, and too small to be sure of at 60% or 100%. And dropping things at random also earned something: 6% in the first row, and about as much as protecting, or more, once half was stored (`checks.py protect`).

## 6. Exploring

Every player so far was handed its goal. Exploring is different: it is neither closing the gap to a goal nor wandering blindly, because what was just found changes where to look next.

`explore.cpp` uses a map of ideas, where each attempt makes a small random change to one known idea. This is not the recipe world of section 5, which has no way for a step to look useless. In the *trap* map, the route that looks closest to the goal is a dead end, and the way out starts by moving away. Twenty hidden "treasures" are scattered on each map, and no player is told about them. Players differ only in which known idea they build on:

- **Need:** the one closest to the goal
- **Random:** any known idea
- **Wanderer:** one of the most recent
- **Explorer:** the one least like everything already known. It is never told the goal.
- **Both:** alternates need and explorer

| Player | Clear map: median attempts to goal | Trap: reached goal | Trap: treasures of 20 | Trap with irrelevant differences: reached goal |
|---|---|---|---|---|
| Need | **195** | 0% | 2.1 | 0% |
| Random | never | 0% | 8.5 | 0% |
| Wanderer | 1,626 | 44% | 15.1 | **40%** |
| **Explorer** | 957 | **87%** | **19.5** | 0% |
| Both | 434 | 5% | 13.3 | 0% in the shorter run |

Clear map: 200 runs of 3,000 attempts. Trap maps: 120 runs of 8,000 attempts (40 for the explorer with irrelevant differences), with standard errors of 5 points or less. In a first batch of 3,000 attempts, few players escaped the trap, and the explorer (11%) was not clearly better than the wanderer (17%), so the longer runs were made with fresh random numbers.

**What it shows**

- When the path is clear, need wins easily. When it is misleading, chasing the goal never worked.
- The explorer beat every chance-driven player in the trap, without knowing there was a goal, and found nearly every treasure.
- Mixing need and exploring did badly in the trap: half its effort kept going back into the dead end.
- **Exploring depends on a sense of what matters.** When ideas could also differ in four irrelevant ways, the explorer kept finding new but pointless differences, and did worse than wandering. An explorer that ignored them would be back in the plain trap map.
- On a trap map with 121 times the area, no player reached the goal more than 4% of the time.

Lehman and Stanley (2011) had already reported the main effect, that searching for novelty alone can beat searching for the goal in a misleading maze.

**What it does not show:** that exploring produces new *wants*. The explorer found things nobody was looking for, but never adopted one as a goal. Its measure of difference was also given to it; the next part lets it be learned.

**In symbols.** The explorer builds on the idea $`i`$ with the largest newness, its average distance to its 10 nearest neighbours among known ideas:

```math
\text{newness}(i) = \frac{1}{10}\sum_{j \in \text{10 nearest}} d(i,j), \qquad d(i,j) = \sqrt{\sum_{k} w_k^2\,(i_k - j_k)^2}
```

In words: an idea is new if little like it is already known. Without taste, every difference $`k`$ counts equally ($`w_k = 1`$), including the pointless ones.

### Taste: experience, and knowing what you don't want

The proposal tested here is that taste comes from experience and from learning what one does *not* want. There are two ways to do that:

- **Crossing out ideas:** "I have tried this enough; leave it."
- **Crossing out differences:** "These ideas differed, yet led to the same thing, so that difference does not matter."

**Crossing out ideas** (trap map, 120 runs each):

| Player | Reached goal | Treasures of 20 |
|---|---|---|
| Random choice, drops an idea after 1–100 tries | 0% at every setting | 8.6–11.6 |
| Goal-chaser, drops an idea after 1–100 tries | 0% at every setting | 2.3–11.2 |
| Goal-chaser, drops a whole *neighbourhood* after 3–300 tries (follow-up) | 0–8%, best at 10 | 4.9–14.8 |

**Crossing out differences** (trap map with four irrelevant differences). These players explore, but learn from their own finds which differences to count:

| Player | Runs | Reached goal | Treasures of 20 |
|---|---|---|---|
| Explorer without taste (above) | 40 | 0% | 12.0 |
| Learns to *discount* pointless differences | 80 | 6% | 14.3 |
| Same, applied to the wrong differences | 80 | 3% | 13.0 |
| **Learns to *ignore* them completely** (follow-up) | 120 | **78%** | **19.1** |
| Same, applied to the wrong differences (follow-up) | 80 | 1% | 10.7 |
| Told from the start what matters | 80 | 85% | 19.5 |

Standard errors are 4 points or less. The follow-ups were designed after seeing the first results, and run once on fresh random numbers.

**Three predictions were made. As first stated, none held.**

1. *Avoiding dead ends lets a goal-chaser escape the trap.* It did not. Leaving one idea behind does not help when a nearly identical one is next to it. Generalising to a neighbourhood helped only slightly.
2. *Such a player learns to ignore pointless differences.* It did learn which they were, giving them 18% of the weight of the ones that mattered, but that was not enough to act on. It worked only once it ruled them out entirely.
3. *Giving up too quickly does worse than wandering.* Dropping ideas did worse than wandering at every setting, so speed was not the reason.

**What it suggests.** Knowing what you don't want can create taste, almost as good as being told, provided it is decisive and is about *kinds of difference*, not single ideas. But it steers and does not drive: joined to curiosity it worked, and joined to a goal or to chance it did not. It also needs some good experience, because a difference can only be seen as pointless by comparing things that were worth finding.

There is an echo of the primes here. The Sieve of Eratosthenes never looks for primes; they are what remains once multiples are crossed out. This is an analogy only.

Meyerson, Lehman and Miikkulainen (2016) had already shown that a search for novelty can learn which differences to count, from experience on earlier tasks.

**Limits:** the learner was given the rule for judging differences and could recognise a find when it met one. Differences here either mattered or did not, which makes decisiveness safe. Where the irrelevant can later become relevant, ruling things out for good could be costly.

**In symbols.** Taste is learned by asking how much ideas differed in aspect $`k`$ when they led to the *same* find. Call that spread $`\sigma_k`$:

```math
w_k \propto \frac{1}{\sigma_k + 0.02}, \qquad \text{decisive taste: } w_k = 0 \ \text{ if } \ w_k < \tfrac12 \max_j w_j
```

In words: if ideas can differ widely in some respect and still give the same result, that respect does not matter.

### Reconsidering: staying open until a contradiction

Ruling things out for good is only safe if what matters never changes. The rule tested here is: *keep an open mind, and when you meet a contradiction, ask questions.*

`reconsider.cpp` uses a simpler world than the maps above. There are 20 kinds of difference, two of which pay off. Everyone learns by trying, and completely rules out whatever does poorly. At a random time near the middle, the world may change in one of two ways:

- **Loud:** what used to work stops working, so failure itself is the contradiction.
- **Quiet:** the old way still works, but something already ruled out has become much better. Nothing goes wrong.

"Hearsay" means now and then learning for free how some random kind turned out. Figures are finds per 100 tries in the last fifth of the run, after the change, averaged over 1,000 runs:

| Player | Loud | Quiet, with hearsay | Quiet, no hearsay | Nothing changes, 20% of hearsay false |
|---|---|---|---|---|
| Closed: never reconsiders | 2 | 30 | 30 | **30** |
| Restless: forgets everything every 2,000 tries | 25 | 66 | 66 | 25 |
| **Waits for a contradiction, then retests** | **30** | **78** | 30 | 25 |
| **Same, and spends 2% of tries checking what it ruled out** | 29 | 76 | **77** | 25 |

The loud column is without hearsay; with it the results are nearly the same. The largest standard error is 0.2.

**The three predictions made beforehand all held:**

1. Being closed is best until the world changes, and then it is stuck.
2. Waiting for contradictions beats reconsidering on a schedule, when contradictions can reach you.
3. When they cannot, waiting does no better than being closed. Only the player that goes looking recovers, and looking costs little.

**A caution.** When some contradictions are false, open players pay for it: with nothing changing, they fell from 30 to 25, because every false alarm had to be checked. Open-mindedness is only as good as what reaches it.

That passive learners miss silent improvements, and that a little deliberate checking fixes it, is well known in research on learning in changing environments (Cao and colleagues 2019; Liu, Lee and Shroff 2018). It is not a new result.

**Limits:** the test for a contradiction and the size of the changes were set by hand, and players retested before changing their view. Believing a contradiction at once was not tried.

**In symbols.** With $`f_k`$ finds in $`n_k`$ tries of kind $`k`$:

```math
\text{rule out } k \ \text{ if } \ \frac{f_k}{n_k} < \tfrac12 \max_j \frac{f_j}{n_j} \quad (n_k \ge 20), \qquad \text{contradiction if} \ \text{ finds in 100 tries} < \tfrac12\,(\text{finds expected})
```

In words: drop what does half as well as your best, and ask questions when life gives you less than half of what you believed it would. Two finds among the last 10 results from something ruled out also count as a contradiction.

## 7. Wanting

The view here is that a want comes from a story, memory or idea that would make life better in some way, and is not a need. A need starts from something missing; a want starts from something imagined. One addition was agreed: a want becomes *yours* when you have questioned the story behind it and still want it. Section 8 suggests that questioning alone is not enough, which is why the opening adds *tried something else*.

In `wanting.py`, needs are met for everyone, which sets quality of life at 0. A want is a story with a promised gain, made by recombining remembered experiences, and pursuing it takes time. Players also hear stories from others. Some of those are *planted*: they promise more and do harm. Examining a want costs a little time, gives a rough taste of the real result, and drops the want if the taste is bad. Average quality of life over 400 lives:

| Player | No planted stories | Half planted | All planted |
|---|---|---|---|
| Needs only | 0 | 0 | 0 |
| Wants, unexamined | 42.8 | 29.4 | 8.5 |
| **Wants, examined** | **44.5** | 42.6 | 40.4 |
| Drops wants at random | 38.2 | 25.4 | 7.5 |
| Own stories only, unexamined | 41.2 | 41.4 | 41.1 |
| Own stories only, examined | 43.6 | **43.6** | **43.5** |

"Planted" is the share of other people's stories. Standard errors are about 0.3 or less.

**Predictions**

- *Needs only stays safe but never improves.* Held, though it follows from how the world was set up.
- *Unexamined wants do worst when many stories are false.* Did not hold. They still beat having no wants on average, because players also followed good stories of their own. They were far more dangerous, though: with every outside story planted, the lowest point of a life averaged −9.5, against −0.2 with examination.
- *Examined wants do best overall.* Held while most stories were honest. Once half or more were planted, trusting only one's own examined stories was slightly better.

**What it suggests**

- Questioning is what helps, not pickiness: dropping wants at random was worse than keeping them all.
- One's own stories need questioning too. Examining them raised quality from about 41 to 43.5.
- **Questioning can be overdone.** The figures above use an examination of 5 ticks, against 50 to pursue a want. At 15 ticks it paid only if there were planted stories to catch (34.6 against 29.4 with half planted, but 36.5 against 42.8 with none). At 50 it did worse than not examining at all.

**In symbols.** For a player's own story, made from two remembered experiences $`e_i, e_j`$ and a spark $`\varepsilon`$:

```math
\text{promise } p = \max_{\text{5 stories}}\left(\frac{e_i + e_j}{2} + \varepsilon\right), \qquad \text{real gain } g = \frac{p}{2} + \text{luck}, \qquad \text{keep the want if } g + \text{noise} > 0
```

In words: we pick the story that promises most, so it usually promises too much. Reality delivers about half, give or take luck. Examining takes a rough taste of $`g`$ before committing.

**What it cannot show:** that any player really wants anything. "Better" was defined from outside, the players could not question that definition, and examination here means testing a result, not reflecting on whether one wants to be someone who wants it. For Frankfurt (1971), it is that kind of reflection that makes a want truly one's own.

## 8. Changing what "better" means

Until here, what counted as better was fixed from outside. In `better.py`, players can change it. That creates a problem: once "better" can move, there is no fixed yardstick. So two things are kept apart: what a player **values**, and how its life **feels** to it, which it can only find out by living.

A life has six aspects. Effort $`a_k`$ is shared among them and has diminishing returns, talents $`r_k`$ differ, and each player starts out valuing only two aspects:

```math
x_k = r_k\sqrt{a_k}, \qquad \text{judged by its values: } \sum_k w_k x_k, \qquad \text{how it feels: } \sum_k h_k x_k + \text{noise}
```

Here $`w`$ is what the player values and $`h`$ is its nature, which it cannot see. Living can also shape nature, at a rate $`\kappa`$:

```math
h \leftarrow (1-\kappa)\,h + \kappa\,\frac{x}{\lVert x\rVert} \qquad (\text{then rescaled to length 1})
```

If $`\kappa = 0`$, better is **discovered**: it was there all along. The larger $`\kappa`$ is, the more better is **created** by living.

Results are shares of the best life possible, averaged over 800 lives:

| Player | By its own values | As it feels, nature fixed | As it feels, nature shaped by living (κ = 0.003) | By the values it started with (nature fixed) |
|---|---|---|---|---|
| Keeps the values it was given | 100% | 47% | 97% | 100% |
| Drifts: values wander at random | 100% | 70% | 84% | 48% |
| Suits itself: comes to value what it has | 100% | **40%** | **100%** | 81% |
| Questions: learns from how life feels | 100% | 53% | 98% | 82% |
| **Questions, and tries what it does not value** | 93% | **92%** | 92% | 44% |

Standard errors are 1 point or less. A second run with different random numbers agreed to within 2 points.

**Predictions**

1. *By its own standards, every life looks perfect.* Held, and it can be proved. The best effort by one's own values is $`a_k \propto (w_k r_k)^2`$, which always reaches the maximum those values allow, whatever they are:

```math
\sum_k w_k x_k = \sqrt{\sum_k (w_k r_k)^2} = \text{the most possible, judged by } w
```

The only player that falls short by its own standards is the one that keeps trying other things. **Feeling that you live up to your values says nothing about whether they are good ones.**

2. *With a fixed nature, questioning beats self-deception, but only when joined to trying things you do not value.* Held. Questioning alone gained little (53%), less even than drifting at random (70%), because a player learns nothing about an aspect it never lives.

3. *The more living shapes nature, the smaller the advantage.* It went further: the advantage **reversed**. When nature follows life fast enough, suiting yourself becomes fully satisfying, and the 10% of effort spent trying other things is wasted.

**So was the self-deceiver deceiving itself?** With a fixed nature, yes: it reached 100% by its own account and 40% in how life felt. With a nature shaped by living, no: it became someone for whom that life was good.

**Growth can look like betrayal.** The player whose life felt best with a fixed nature scored lowest, 44%, by the values it started with.

**Created or discovered: a way to tell.** Each life was run twice, with the same nature and talents but different starting values. The table shows how alike the two sets of final values were, where 1 is identical. Unrelated starting values score about 0.3.

| Player | κ = 0 | κ = 0.001 | κ = 0.01 |
|---|---|---|---|
| Suits itself | 0.26 | 0.26 | 0.25 |
| Questions | 0.30 | 0.25 | 0.27 |
| Questions, and tries | **0.96** | 0.92 | 0.85 |

If better is discovered, two honest searchers with the same nature end up agreeing. The more it is created, the more their histories pull them apart. Section 1 found that a single history could not separate "created" from "there all along" in one model. Comparing *repeated* lives can, at least here. Only a player that truly searches gives a clear answer, and real lives cannot be run twice.

**Questioning alone was not enough.** Twins that only questioned ended up no more alike than strangers: mostly, they kept to what they had been handed. Twins that also tried what they did not value ended up with nearly the same values, as long as their nature was fixed or changed slowly. Only then did what they valued stop depending on what they had been handed. That is why the opening says a want becomes yours when you have questioned it, *tried something else*, and still want it.

**Limits.** Splitting life into values and feelings was a choice made here, and it takes for granted that how life feels is worth listening to. A player whose feelings mislead it, as in addiction, would be led astray by the same rule. The rule for changing values was also given, so these players change their idea of better without choosing how to change it.

That self-serving values are satisfied by definition is a known idea in philosophy, where it is called adaptive preference. Whether preferences are discovered or created is an old question too: Plott (1996) argued that people discover them through experience, and Slovic (1995) that they are often constructed in the act of choosing.

## What stands and what does not

| Claim | Status |
|---|---|
| Novelty favours imagination | Supported in a toy model |
| Imagination lets self-made novelty take off | Supported in a toy model, in about a quarter of runs. What takes off is mostly repetition |
| Outside storage lets dependency build depth | Supported in a toy model; already argued by others |
| Letting go helps once foundations are stored | Supported in a toy model |
| Protecting foundations pays | For the group, in a toy model, when little is stored outside. Not for whoever does it |
| Novelty has a ½ line of the same form as RH | Holds in the triggering model; already published by others. Still an analogy to RH itself |
| θ off ½ means discoveries build on each other | Rejected in both directions |
| θ off ½ means early luck, or a hidden difference, keeps mattering | Supported in these models |
| Necessity by itself pushes θ below ½ | Rejected. True only if the needs arrive steadily |
| Necessity makes invention track need | Supported in a toy model, where effort responds to unmet need; already argued by others from patent records |
| Independent double inventions show need | Rejected. Fads produce them too |
| ½ separates chance from emergence through memory | Holds for the memory walks and the triggering model; established mathematics |
| RH itself bears on emergence | Open. Shared mathematical form, no shared cause shown |
| Agency = changing your own θ, or F > 0 | Rejected |
| Reliable copying alone unlocks depth | Did not unlock depth here. Others disagree (section 5) |
| Exploring beats chasing the goal when the path misleads | Supported in a toy model; already published by others |
| Exploring beats chance | Supported, but only when it judges difference by what matters |
| Taste can be learned by ruling out what does not matter | Supported in a toy model, in a follow-up, when done decisively |
| Avoiding dead ends is enough by itself | Rejected |
| Waiting for contradictions is a good rule | Supported in a toy model, if contradictions can reach you |
| Something must also go looking for them | Supported in a toy model, when a change is quiet |
| Wants built from stories improve life beyond needs | Supported in a toy model, partly by construction |
| Examining wants protects against planted stories | Supported in a toy model, when examining is cheap |
| Examined wants are truly one's own | A proposed definition. In the repeated lives of section 8, questioning alone was not enough; it also took trying |
| Living up to one's own values shows they are good ones | Rejected, with a proof for this model |
| Better values can be found by questioning and trying | Supported in a toy model, when nature is fixed or changes slowly |
| Valuing whatever one has is always self-deception | Rejected. It can come true when living shapes nature |
| Created and discovered values can be told apart | Supported in a toy model, only by comparing repeated lives |
| Exploring creates new wants | Not tested |
| Any of this proves ultimate free will | Not shown. "Agency" here is a capacity, compatible with determinism |

## Limits

- All of these are small models with rules chosen by hand.
- Imagination was available as an option; evolution tuned it but did not invent it.
- Outside storage was free, perfect and supplied, not invented by the players.
- Forgetting followed fixed rules in the runs reported here, so nobody freely chose what to forget.
- An early version of the loop experiment forced inventions to grow by construction. It was corrected before the results above.
- Assembly theory itself is contested: critics argue its index amounts to a form of data compression (Zenil and colleagues, arXiv:2403.06629), and its authors disagree (Kempes and colleagues, arXiv:2406.12176).

## Next tests

1. **Misleading feelings:** what if how life feels cannot be trusted, as in addiction?
2. **Trust:** let players learn whose contradictions are worth checking.
3. **Created or hidden?** Find a test that separates a world where novelty is made along the way from one where it was there all along. θ cannot do it.
4. **Storage:** make players invent and pay for it. Does "writing" emerge? Liu (2026) has nearly tested this, with writing offered as a costly option. Mostly it did not catch on. It got a weak foothold only when the task was too hard to relearn in one life.
5. **Forgetting:** let the choice of what to forget evolve alongside storage.

## Running the code

Needs Python 3 with NumPy, and a C++17 compiler. Run from this folder.

```sh
python3 code/surprise.py
python3 code/players.py 1            # seed
g++ -O2 -std=c++17 -o novelty code/novelty.cpp
./novelty triggered_slow 1           # world, seed
g++ -O3 -march=native -ffast-math -std=c++17 -o crossover code/crossover.cpp
./crossover 6 100000                 # nu, steps
python3 code/far.py                  # long-range check of the formula
g++ -O2 -std=c++17 -o necessity code/necessity.cpp
./necessity pressure_random_needs 1  # world, seed
g++ -O3 -march=native -std=c++17 -o explore code/explore.cpp
./explore trap different 11 8000 40  # map, player, seed, attempts, runs
g++ -O2 -std=c++17 -o reconsider code/reconsider.cpp
./reconsider quiet 0 0 seeks:.02 1   # change, hearsay, share false, player, seed
python3 code/evolve.py 12            # number of evolutions
python3 code/wanting.py 1            # seed
python3 code/better.py 1             # seed
g++ -O2 -std=c++17 -o loop code/loop.cpp
./loop test 0                        # checks assembly indices against brute force
./loop self_made 101 14              # condition, seed, size limit
g++ -O2 -std=c++17 -o web code/web.cpp
./web fashion .95 1 1 8 0 400 200    # policy, accuracy, foundations required, seed, memory, library, generations, people
python3 code/checks.py primes        # the added checks: primes, takeoff or protect
```

Conditions for `loop`: `self_made`, `no_imagination`, `scrambled`, `outside`, `frozen`, `no_selection`. The last was only run at size limit 14, because it was too slow at 24.

Raw output for the novelty, necessity, exploring, taste, reconsidering, wanting and better tests and for sections 4 and 5 is in [`results/`](results). Except for `wanting.csv`, `better.csv`, `checks.csv` (the added checks) and `replay.csv` (for [Run it again](run-it-again.md)), files there have no header row; the column order follows the `printf` line in each program. `necessity.csv` has the number of ticks added as a first column (`default` is 100,000, or 10,000 for `bred_growing_effort`), and its gap columns only mean something where needs arrive over time. `explore_long.csv` has the seed as its first column; as do `taste.csv` and `taste_followup.csv`; the code calls the explorer `different` and the wanderer `newest`. The last column of the taste files is the final weight on irrelevant differences relative to relevant ones (`inf` when all relevant ones were ignored in some run). `web_grid.csv` leaves out the memory, library, generations and people columns (8, 0, 400, 200).

## References

- Arthur, W. B. & Polak, W. (2006). The evolution of technology within a simple computer model. *Complexity* 11(5), 23–31.
- Bhattacharya, R. N., Gupta, V. K. & Waymire, E. (1983). The Hurst effect under trends. *Journal of Applied Probability* 20(3), 649–662.
- Campbell, D. T. (1960). Blind variation and selective retention in creative thought as in other knowledge processes. *Psychological Review* 67, 380–400.
- Cao, Y., Wen, Z., Kveton, B. & Xie, Y. (2019). Nearly optimal adaptive procedure with change detection for piecewise-stationary bandit. *Proceedings of AISTATS 2019*. [arXiv:1802.03692](https://arxiv.org/abs/1802.03692)
- Dawkins, R. (1976). *The Selfish Gene*. Source of the word "meme".
- Donald, M. (1991). *Origins of the Modern Mind*.
- Frankfurt, H. G. (1971). Freedom of the will and the concept of a person. *Journal of Philosophy* 68, 5–20.
- Henrich, J. (2004). Demography and cultural evolution. *American Antiquity* 69. Disputed by Vaesen and colleagues.
- Hurst, H. E. (1951). Long-term storage capacity of reservoirs. *Transactions of the American Society of Civil Engineers* 116, 770–808.
- Kauffman, L. & Sabelli, H. (2007). Riemann's zeta function and the prime series display a biotic pattern of diversification, novelty, and complexity. *Proceedings of the International Conference on Complex Systems*. [online](https://www.semanticscholar.org/paper/Riemann-%E2%80%99-s-zeta-function-and-the-prime-series-a-of-Kauffman-Sabelli/ac4673ccbd8ac36b4c15e5541bdd5ce21e0bb0b3)
- Kempes, C. P. et al. (2025). Assembly theory and its relationship with computational complexity. *npj Complexity* 2, 27. [arXiv:2406.12176](https://arxiv.org/abs/2406.12176)
- Lehman, J. & Stanley, K. O. (2011). Abandoning objectives: evolution through the search for novelty alone. *Evolutionary Computation* 19(2), 189–223.
- Lewis, H. M. & Laland, K. N. (2012). Transmission fidelity is the key to the build-up of cumulative culture. *Philosophical Transactions of the Royal Society B* 367, 2171–2180. [doi:10.1098/rstb.2012.0119](https://doi.org/10.1098/rstb.2012.0119)
- Liu, C. (2026). Time without death: finitude, social order, and what machines lack. [arXiv:2606.13988](https://arxiv.org/abs/2606.13988)
- Liu, F., Lee, J. & Shroff, N. (2018). A change-detection based framework for piecewise-stationary multi-armed bandit problem. *Proceedings of AAAI 2018*. [arXiv:1711.03539](https://arxiv.org/abs/1711.03539)
- Mandelbrot, B. B. & Wallis, J. R. (1968). Noah, Joseph, and operational hydrology. *Water Resources Research* 4(5), 909–918.
- Maynard Smith, J. & Szathmáry, E. (1995). *The Major Transitions in Evolution*.
- Mesoudi, A. et al. (2025). From information free-riding to information sharing: how have humans solved the cooperative dilemma at the heart of cumulative cultural evolution? *Philosophical Transactions of the Royal Society B* 380, 20240258.
- Meyerson, E., Lehman, J. & Miikkulainen, R. (2016). Learning behavior characterizations for novelty search. *Proceedings of GECCO 2016*, 149–156.
- Ogburn, W. F. & Thomas, D. (1922). Are inventions inevitable? *Political Science Quarterly* 37, 83–98.
- Plott, C. R. (1996). Rational individual behaviour in markets and social choice processes: the discovered preference hypothesis. In *The Rational Foundations of Economic Behaviour*, 225–250.
- Schmookler, J. (1966). *Invention and Economic Growth*. Questioned by Kleinknecht and Verspagen (1990).
- Schoenfeld, L. (1976). Sharper bounds for the Chebyshev functions θ(x) and ψ(x). II. *Mathematics of Computation*. The explicit √x log x bound under RH.
- Schütz, G. M. & Trimper, S. (2004). Elephants can always remember. *Physical Review E* 70, 045101(R).
- Sharma, A. et al. (2023). Assembly theory explains and quantifies selection and evolution. *Nature* 622, 321–328.
- Simonton, D. K. (1979). Multiple discovery and invention: zeitgeist, genius, or chance? *Journal of Personality and Social Psychology* 37, 1603–1616. [online](https://www.researchgate.net/publication/232501964_Multiple_discovery_and_invention_Zeitgeist_genius_or_chance)
- Slovic, P. (1995). The construction of preference. *American Psychologist* 50, 364–371.
- Tria, F., Loreto, V., Servedio, V. D. P. & Strogatz, S. H. (2014). The dynamics of correlated novelties. *Scientific Reports* 4, 5890.
- Tria, F., Loreto, V. & Servedio, V. D. P. (2018). Zipf's, Heaps' and Taylor's laws are determined by the expansion into the adjacent possible. *Entropy* 20, 752. [doi:10.3390/e20100752](https://doi.org/10.3390/e20100752)
- Tria, F., Crimaldi, I., Aletti, G. & Servedio, V. D. P. (2020). Taylor's law in innovation processes. *Entropy* 22, 573. [doi:10.3390/e22050573](https://doi.org/10.3390/e22050573)
- Zwirner, E. & Thornton, A. (2015). Cognitive requirements of cumulative culture: teaching is useful but not essential. *Scientific Reports* 5, 16781. [doi:10.1038/srep16781](https://doi.org/10.1038/srep16781)
- Radiolab (2007). [Emergence](https://radiolab.org/podcast/91500-emergence/transcript).
