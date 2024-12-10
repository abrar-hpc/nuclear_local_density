---
layout: presentation
---
{% raw %}

class: titlepage

.title[
Presentation template - [Fork me !!!](https://github.com/dubrayn/dubrayn.github.io)
]

.subtitle[
N. Dubray - ENSIIE - 2024
]

.row[
`$$\int_{-\infty}^\infty f(x)e^{-x^2} dx \simeq \sum_{i=0}^{n-1}w_if(x_i)$$`
]

.footnote[
[:book:](../index.html)
]

???

Some slide notes.

Some math can be put inline `$a = \sqrt{b^2+c^2}$` or as

`$$a_{0}=\frac{1}{4}b_{1}$$`

Some items:
* first
* second
* third

---
layout: true
class: animated fadeIn middle numbers

.footnote[
Presentation template - N. Dubray - ENSIIE - 2024 - [:book:](../index.html)
]

---

# `remark.js` ??? WTF ?

* `remark.js` is a simple HTML5 + javascript presentation tool.

  :arrow_right: to view your presentation, you only need a web browser (even offline).

* the presentation description is written in **markdown** in the source file.

  :arrow_right: the markdown code for this slide starts like this:

```markdown
# `remark.js` ??? WTF ?

* `remark.js` is a simple HTML5 + javascript presentation tool.

  :arrow_right: to view your presentation, you only need a web browser (even offline).



```

* some extensions allow to include code, `$\LaTeX$`, tables, diagrams, emojis...

---

# :warning: important remark for firefox users

Browsing a **local** `remark.js` presentation and some content does not work (asciinema...) ?

1. go to *`about:config`*,

2. search for the *`origin_policy`* pattern,

3. set the property *`security.fileuri.strict_origin_policy`* to *`false`*.

.hcenter.shadow.w80.animated.fadeInUp.wait1s[
![](images/firefox_config.png)
]


---

class: toc top
# Example of a table of content

1. First section
--

  1. First subsection
--

  2. Second subsection
--

2. Second section
  * First subsection
--

2. Third section
  1. First subsection

---

# :clipboard: Example of table

## A table
.hcenter[
| Points                  | `git` | `doxygen` | `VTK` | `python` | `gdb` | `MPI` | `$\LaTeX$` | `LAPACK` |
|:------------------------|:-----:|:---------:|:-----:|:--------:|:-----:|:-----:|:------------:|:--------:|
| *0*. What ?             |       |           |       |          |       |       |              |          |
| *1*. I tried it once... |       |           |       |          |       |       |              |          |
| *2*. I use it.          |       |           |  :+:  |          |  :+:  |       |              |          |
| *3*. I love it !        |  :+:  |    :+:    |       |   :+:    |       |  :+:  |      :+:     |    :+:   |
]

.hcenter[Centered caption]

## Some math
`$$\int_0^\infty f(x)e^{-x} dx \simeq \sum_{i=0}^{n-1}w_if(x_i)$$`

---

# How to show a terminal capture or some code ?

* Show a colored terminal capture with `gnome-terminal` "copy as HTML":

<pre><code><font color="#FFFFFF">[</font><font color="#FFFD00">dubrayn</font><font color="#FFFFFF">@</font><font color="#23FD00">dell5290</font><font color="#FFFFFF">:</font><font color="#14FFFF">~</font><font color="#FFFFFF">]</font> <font color="#19CB00">duf</font>
╭────────────────────────────────────────────────────────────────────────────────────────────────────╮
│ 3 local devices                                                                                    │
├────────────────────────┬────────┬────────┬─────────────────────┬──────────┬────────────────────────┤
│ MOUNTED ON    │   SIZE │   USED │  AVAIL │         USE%        │ TYPE     │ FILESYSTEM             │
├───────────────┼────────┼────────┼────────┼─────────────────────┼──────────┼────────────────────────┤
│ <font color="#71BEF2">/</font>             │ 466.9G │ 347.8G │  <font color="#A8CC8C">95.3G</font> │ <font color="#DBAB79">[#######...]  74.5%</font> │ <font color="#B9BFCA">ext4</font>     │ <font color="#B9BFCA">/dev/ubuntu--vg/root</font>   │
│ <font color="#71BEF2">/boot/efi</font>     │ 511.0M │   6.1M │ <font color="#E88388">504.9M</font> │ <font color="#A8CC8C">[..........]   1.2%</font> │ <font color="#B9BFCA">vfat</font>     │ <font color="#B9BFCA">/dev/nvme0n1p1</font>         │
│ <font color="#71BEF2">/home/dubrayn</font> │ 466.9G │ 347.8G │  <font color="#A8CC8C">95.3G</font> │ <font color="#DBAB79">[#######...]  74.5%</font> │ <font color="#B9BFCA">ecryptfs</font> │ <font color="#B9BFCA">/home/dubrayn/.Private</font> │
╰───────────────┴────────┴────────┴────────┴─────────────────────┴──────────┴────────────────────────╯
╭──────────────────────────────────────────────────────────────────────────────────────╮
│ 3 special devices                                                                    │
├────────────────┬──────┬────────┬───────┬─────────────────────┬──────────┬────────────┤
│ MOUNTED ON     │ SIZE │   USED │ AVAIL │         USE%        │ TYPE     │ FILESYSTEM │
├────────────────┼──────┼────────┼───────┼─────────────────────┼──────────┼────────────┤
│ <font color="#71BEF2">/dev</font>           │ 7.7G │     0B │  <font color="#DBAB79">7.7G</font> │                     │ <font color="#B9BFCA">devtmpfs</font> │ <font color="#B9BFCA">udev</font>       │
│ <font color="#71BEF2">/run</font>           │ 1.5G │   2.3M │  <font color="#DBAB79">1.5G</font> │ <font color="#A8CC8C">[..........]   0.1%</font> │ <font color="#B9BFCA">tmpfs</font>    │ <font color="#B9BFCA">tmpfs</font>      │
│ <font color="#71BEF2">/run/lock</font>      │ 5.0M │   4.0K │  <font color="#E88388">5.0M</font> │ <font color="#A8CC8C">[..........]   0.1%</font> │ <font color="#B9BFCA">tmpfs</font>    │ <font color="#B9BFCA">tmpfs</font>      │
╰────────────────┴──────┴────────┴───────┴─────────────────────┴──────────┴────────────╯
</code></pre>

* Show some code with syntax highlighting:

```python
import sys

print("Hello !")
```

---

class: middle
# Example of an `asciinema` capture

.hcenter[
<asciinema-player src="scripts/example.cast"></asciinema-player>
]

:arrow_right: record your shell sessions with

```shell
$ asciinema rec
```

---

# Want to include some emojis ? :joy:

**Yes you can** :exclamation: :smile: :grinning: :trollface:

:arrow_right: It is quite easy ! :+1:

Try not to over-use it :blue_heart: :star2: :musical_note: :v: :panda_face: :cool: !

---

# Want to include some math ? (`$a=\frac{\sqrt{b^2}}{c}$`)

You can include some **inline math** like **`$\sum_aw_a=4$`**, or centered equations like
`$$\sum_k\frac{1}{k^2}=\frac{\pi^2}{6}.$$`
Let us suppose that
`$$M\equiv\left[\begin{array}{ccc}1&0&0\\0&0&1\\0&1&0\end{array}\right],$$`
one can check that
`$$M \neq M^tM.$$`

----

Final expression for `$a(x)$`:
`$$a(x) = \frac{A_0}{1 + x^2}+O\left(x^{-3}\right).$$`

---

class: top
# Want some item lists ?

A simple item list :
* first element
* second element
* third element
* last element

A simple *enumerated* list (with pauses between items):
1. :melon: melon
--

1. :apple: apple
--

1. :banana: banana
--

1. :grapes: grapes

Take a look at the markdown source to see that an exact numbering is not needed :
```
1. :melon: melon
--

1. :apple: apple
--

1. :banana: banana
--

1. :grapes: grapes

```

---

# Some tables / blocks ?

.hcenter[
| Example table           | `git` | `doxygen` | `VTK` | `python` | `gdb` | `MPI` | `$\LaTeX$` | `LAPACK` |
|:------------------------|:-----:|:---------:|:-----:|:--------:|:-----:|:-----:|:------------:|:--------:|
| *0*. What ?             |       |           |       |          |       |       |              |          |
| *1*. I tried it once... |       |           |       |          |       |       |              |          |
| *2*. I use it.          |       |           |  :+:  |          |  :+:  |       |              |          |
| *3*. I love it !        |  :+:  |    :+:    |       |   :+:    |       |  :+:  |      :+:     |    :+:   |
]

.hcenter[This is a serious table.]
.block[ Some text in a box, with some math: `$$a=b$$` ]
some text
.alert[ Some important text in a box, with some math: `$$\pi \simeq 3.1415926535$$` ]

---

class: middle

# A chart with `mermaid.js`

.mermaid[
    sequenceDiagram
        Alice->>+Bob: git clone
        Bob-->>-Alice: cloning
        Carol->>+Bob: git clone
        Bob-->>-Carol: cloning
				Note over Alice: commits
				Note over Carol: commits
				Alice->>+Bob: git push
        Bob-->>-Alice: new HEAD
				Carol->>+Bob: git push
        Bob-->>-Carol: not OK
]

---

# Highlight some text / include images

.noflex[
.rightf.w20[
 ![](images/wikipedia_logo.png)
]

## Scientific method
1. Define a question
2. Gather information and resources (observe)
3. Form an explanatory hypothesis
4. Test the hypothesis by *performing an experiment* and collecting data in a **reproducible manner**
5. Analyze the data
6. Interpret the data and draw conclusions that serve as a starting point for new hypothesis
7. **Publish results**
8. Retest (frequently done **by other scientists**)
]

---

# How can I insert images ?

.noflex[
Use **`![](image.png)`**

## Some justified text wrapping around a floating image:

Lorem ipsum morbi taciti id adipiscing sed magna integer arcu eros nibh tortor interdum ultricies senectus accumsan, lacus suscipit a cursus pretium pellentesque est arcu blandit duis vivamus condimentum rhoncus molestie.

.block.rightf.w20.animated.fadeInRight.wait1s[ ![](images/wikipedia_logo.png).hcenter[Wikipedia logo] ]

Fames quisque volutpat lacus cursus semper varius erat habitant, luctus litora sed pulvinar himenaeos quis sit, vel fermentum taciti posuere fusce quisque tincidunt ut congue aliquam eget.

.block.leftf.w30.animated.fadeInLeft.wait1s[
Some text in a floating box... `$$\sum_i \hat{\pi}\left[u_i^2\right]=1$$`
]

`$$a=1+2+3+4+5+6+\ldots$$`
Fames quisque volutpat lacus cursus semper varius erat habitant, luctus litora sed pulvinar himenaeos quis sit, vel fermentum taciti posuere fusce quisque tincidunt ut congue aliquam eget.
Fames quisque volutpat lacus cursus semper varius erat habitant, luctus litora sed pulvinar himenaeos quis sit, vel fermentum taciti posuere fusce quisque tincidunt ut congue aliquam eget.
Fames quisque volutpat lacus cursus semper varius erat habitant, luctus litora sed pulvinar himenaeos quis sit, vel fermentum taciti posuere fusce quisque tincidunt ut congue aliquam eget.
]

---

class: middle
# Animate ?

Yes, you can animate things.

.block.animated.fadeInRight[
* Here is a sliding *block of text*.
* On two lines.
]

.animated.wait1s.fadeIn[Some text fading in...]

.alert.animated.wait2s.fadeInLeft[Another block :v:
`$$\int_0^1 x^2 dx = \left[ \frac{x^3}{3} \right]_0^1 $$`]

.animated.wait3s.fadeIn[and...]

.hcenter.block.animated.wait4s.fadeInUp[Some final text with some math :panda_face: !!! `$$a=b$$`]

---

# some `git` graphs

.row[
.column.w30[
This is a serious `git` graph made with `gitgraph.js`.
]
.column.w65[
<canvas id='gitExample0'></canvas>
]
]

---

class: hcenter, middle
# Include a video

<video controls="yes" preload="auto" width="100%" height="auto" data-setup="{}" loop>
<source src="videos/toto.webm" type="video/webm" />
</video>

---

# Include a tree

A tree ? really ?
.alert.tree.hcenter[
This
* is a
    * **tree**
* like
    * no
        * other
]

---

# Plot with `Bokeh.js`

<div id='bokeh00' class='hcenter'></div>

---

# Another plot with `Bokeh.js`

<div id='bokeh01' class='hcenter'></div>

---

# Plot with `Plotly.js`

<div id='plotly00' class='hcenter shadow'></div>
<div id='plotly01' class='hcenter shadow'></div>

???

:warning: BUG: due to a `scale()` rule in the CSS of `remark.js`, mouse coordinates in the plots are wrong.

---

# Include `VTK` pipelines with [`vtk.js`](https://kitware.github.io/vtk-js/)

<iframe src="./vtk00.html" width="100%" height="500px"></iframe>

---

class: hcenter, middle
# Conclusion

**That's all folks !**

Start playing with this by simply editing the source file.

Did you try the presentation mode (by pressing **p**) ?

You can also get some help by pressing **h**.

???

Holy :cow: !!! I can put notes on my slides !?!

{% endraw %}
[]: # (End of the file)
```