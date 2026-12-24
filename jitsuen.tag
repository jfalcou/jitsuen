<?xml version='1.0' encoding='UTF-8' standalone='yes' ?>
<tagfile doxygen_version="1.16.1" doxygen_gitid="669aeeefca743c148e2d935b3d3c69535c7491e6">
  <compound kind="struct">
    <name>jsn::frame</name>
    <filename>structjsn_1_1frame.html</filename>
    <member kind="variable">
      <type>std::uint8_t *</type>
      <name>pixels</name>
      <anchorfile>structjsn_1_1frame.html</anchorfile>
      <anchor>a41b55f537e9daf4dea55f3cd584f3933</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>width</name>
      <anchorfile>structjsn_1_1frame.html</anchorfile>
      <anchor>a2474a5474cbff19523a51eb1de01cda4</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>height</name>
      <anchorfile>structjsn_1_1frame.html</anchorfile>
      <anchor>ad12fc34ce789bce6c8a05d8a17138534</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>stride</name>
      <anchorfile>structjsn_1_1frame.html</anchorfile>
      <anchor>a08f66a6870d87afcd5dc1b60d1019692</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>jsn::kernel</name>
    <filename>structjsn_1_1kernel.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>version</name>
      <anchorfile>structjsn_1_1kernel.html</anchorfile>
      <anchor>aad880fc4455c253781e8968f2239d56f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>char const  *</type>
      <name>name</name>
      <anchorfile>structjsn_1_1kernel.html</anchorfile>
      <anchor>a5f1de76dd5d451949e12c0fbc966ca70</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>char const  *</type>
      <name>isa</name>
      <anchorfile>structjsn_1_1kernel.html</anchorfile>
      <anchor>a1590e82d70c6554e8e14efb863011cf7</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>inputs</name>
      <anchorfile>structjsn_1_1kernel.html</anchorfile>
      <anchor>a0bf444cb227a40151be0b5220b5b92bf</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>param const  *</type>
      <name>params</name>
      <anchorfile>structjsn_1_1kernel.html</anchorfile>
      <anchor>a06cff44659f68bc1280e28657730994f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>count</name>
      <anchorfile>structjsn_1_1kernel.html</anchorfile>
      <anchor>ad43c3812e6d13e0518d9f8b8f463ffcf</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>void(*</type>
      <name>process</name>
      <anchorfile>structjsn_1_1kernel.html</anchorfile>
      <anchor>ab04683ecdeef805f77b7b71182ed7c77</anchor>
      <arglist>)(frame const *in, frame *out, param const *params)</arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>jsn::library</name>
    <filename>classjsn_1_1library.html</filename>
    <member kind="function">
      <type></type>
      <name>library</name>
      <anchorfile>classjsn_1_1library.html</anchorfile>
      <anchor>a73a39aacca17c0311425a55d9545175e</anchor>
      <arglist>() noexcept=default</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>library</name>
      <anchorfile>classjsn_1_1library.html</anchorfile>
      <anchor>ae6350abb48e8fdbc5cd52a690e57070b</anchor>
      <arglist>(std::filesystem::path const &amp;file)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>library</name>
      <anchorfile>classjsn_1_1library.html</anchorfile>
      <anchor>acf177872df9aa5f79ab81d99435206f8</anchor>
      <arglist>(library &amp;&amp;other) noexcept</arglist>
    </member>
    <member kind="function">
      <type>library &amp;</type>
      <name>operator=</name>
      <anchorfile>classjsn_1_1library.html</anchorfile>
      <anchor>a3f42d04da818624806b06b05c06595c2</anchor>
      <arglist>(library &amp;&amp;other) noexcept</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>~library</name>
      <anchorfile>classjsn_1_1library.html</anchorfile>
      <anchor>a8c1205b2592a9339e753cc38f13220c4</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>load_status</type>
      <name>status</name>
      <anchorfile>classjsn_1_1library.html</anchorfile>
      <anchor>a94e9f488bde1decad8ff6d12bed79c93</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>operator bool</name>
      <anchorfile>classjsn_1_1library.html</anchorfile>
      <anchor>a420e60e9788bfa3b52aa3aab72ea3a5e</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>kernel const *</type>
      <name>description</name>
      <anchorfile>classjsn_1_1library.html</anchorfile>
      <anchor>aa7000a4a0bea21c9e6a08a36e8c41749</anchor>
      <arglist>() const noexcept</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>jsn::param</name>
    <filename>structjsn_1_1param.html</filename>
    <member kind="variable">
      <type>char const  *</type>
      <name>name</name>
      <anchorfile>structjsn_1_1param.html</anchorfile>
      <anchor>a5f1de76dd5d451949e12c0fbc966ca70</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>min</name>
      <anchorfile>structjsn_1_1param.html</anchorfile>
      <anchor>aad36546e8175d2922bee165fe028fedc</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>max</name>
      <anchorfile>structjsn_1_1param.html</anchorfile>
      <anchor>a0b0ede69e8156eb97acc579b88e883de</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>value</name>
      <anchorfile>structjsn_1_1param.html</anchorfile>
      <anchor>aee90379adb0307effb138f4871edbc5c</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>jsn::version_type</name>
    <filename>structjsn_1_1version__type.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>major</name>
      <anchorfile>structjsn_1_1version__type.html</anchorfile>
      <anchor>ac8947941479c38403a09c14a60b03f01</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>minor</name>
      <anchorfile>structjsn_1_1version__type.html</anchorfile>
      <anchor>aec7b96885baf2e6f10efbdef9d935a0b</anchor>
      <arglist></arglist>
    </member>
    <member kind="friend">
      <type>friend constexpr auto</type>
      <name>operator&lt;=&gt;</name>
      <anchorfile>structjsn_1_1version__type.html</anchorfile>
      <anchor>ae037622c2caf4c770bb285d20d064054</anchor>
      <arglist>(version_type, version_type)=default</arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>jsn</name>
    <filename>namespacejsn.html</filename>
    <class kind="struct">jsn::frame</class>
    <class kind="struct">jsn::param</class>
    <class kind="struct">jsn::kernel</class>
    <class kind="class">jsn::library</class>
    <class kind="struct">jsn::version_type</class>
    <member kind="enumeration">
      <type></type>
      <name>load_status</name>
      <anchorfile>group__jitsuen__loader.html</anchorfile>
      <anchor>ga2b14e1624e16eaf34f0b43e65a21d10e</anchor>
      <arglist></arglist>
      <enumvalue file="group__jitsuen__loader.html" anchor="gga2b14e1624e16eaf34f0b43e65a21d10ea2430fe39e225818bd957ed4cb53eb770">loaded</enumvalue>
      <enumvalue file="group__jitsuen__loader.html" anchor="gga2b14e1624e16eaf34f0b43e65a21d10ea2d118b2e0860f169b66dac15489420eb">no_library</enumvalue>
      <enumvalue file="group__jitsuen__loader.html" anchor="gga2b14e1624e16eaf34f0b43e65a21d10ea2bbf61b128464299a84ba3921dfd0883">no_description</enumvalue>
      <enumvalue file="group__jitsuen__loader.html" anchor="gga2b14e1624e16eaf34f0b43e65a21d10eadb458540518d82d3cb8ace4f1bc4eb33">wrong_version</enumvalue>
    </member>
    <member kind="variable">
      <type>constexpr int</type>
      <name>interface_version</name>
      <anchorfile>group__jitsuen__interface__version.html</anchorfile>
      <anchor>ga66006f2fc4ca90666e1b27be6d830271</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>constexpr version_type</type>
      <name>version</name>
      <anchorfile>group__jitsuen__version.html</anchorfile>
      <anchor>ga388fa63f6639fe9a92973535f548a719</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>constexpr char const  *</type>
      <name>codename</name>
      <anchorfile>group__jitsuen__codename.html</anchorfile>
      <anchor>gaa289ee8afda44499a68bcedc1310cf48</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>jitsuen_kernels</name>
    <title>Kernel Interface</title>
    <filename>group__jitsuen__kernels.html</filename>
    <subgroup>jitsuen_interface_version</subgroup>
    <subgroup>jitsuen_jsn_isa</subgroup>
    <subgroup>jitsuen_jsn_kernel</subgroup>
    <class kind="struct">jsn::frame</class>
    <class kind="struct">jsn::param</class>
    <class kind="struct">jsn::kernel</class>
  </compound>
  <compound kind="group">
    <name>jitsuen_interface_version</name>
    <title>interface_version</title>
    <filename>group__jitsuen__interface__version.html</filename>
    <member kind="variable">
      <type>constexpr int</type>
      <name>jsn::interface_version</name>
      <anchorfile>group__jitsuen__interface__version.html</anchorfile>
      <anchor>ga66006f2fc4ca90666e1b27be6d830271</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>jitsuen_jsn_isa</name>
    <title>JSN_ISA</title>
    <filename>group__jitsuen__jsn__isa.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>JSN_ISA</name>
      <anchorfile>group__jitsuen__jsn__isa.html</anchorfile>
      <anchor>gab550887a2d77d6bd3b9db2d96708dcfb</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>jitsuen_jsn_kernel</name>
    <title>JSN_KERNEL</title>
    <filename>group__jitsuen__jsn__kernel.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>JSN_KERNEL</name>
      <anchorfile>group__jitsuen__jsn__kernel.html</anchorfile>
      <anchor>ga2260fe8d0da821d42195b9229b46fd63</anchor>
      <arglist>(k)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>jitsuen_loader</name>
    <title>Kernel Loading</title>
    <filename>group__jitsuen__loader.html</filename>
    <class kind="class">jsn::library</class>
    <member kind="enumeration">
      <type></type>
      <name>jsn::load_status</name>
      <anchorfile>group__jitsuen__loader.html</anchorfile>
      <anchor>ga2b14e1624e16eaf34f0b43e65a21d10e</anchor>
      <arglist></arglist>
      <enumvalue file="group__jitsuen__loader.html" anchor="gga2b14e1624e16eaf34f0b43e65a21d10ea2430fe39e225818bd957ed4cb53eb770">loaded</enumvalue>
      <enumvalue file="group__jitsuen__loader.html" anchor="gga2b14e1624e16eaf34f0b43e65a21d10ea2d118b2e0860f169b66dac15489420eb">no_library</enumvalue>
      <enumvalue file="group__jitsuen__loader.html" anchor="gga2b14e1624e16eaf34f0b43e65a21d10ea2bbf61b128464299a84ba3921dfd0883">no_description</enumvalue>
      <enumvalue file="group__jitsuen__loader.html" anchor="gga2b14e1624e16eaf34f0b43e65a21d10eadb458540518d82d3cb8ace4f1bc4eb33">wrong_version</enumvalue>
    </member>
  </compound>
  <compound kind="group">
    <name>jitsuen_configuration</name>
    <title>Configuration</title>
    <filename>group__jitsuen__configuration.html</filename>
    <subgroup>jitsuen_version</subgroup>
    <subgroup>jitsuen_codename</subgroup>
    <class kind="struct">jsn::version_type</class>
  </compound>
  <compound kind="group">
    <name>jitsuen_version</name>
    <title>version</title>
    <filename>group__jitsuen__version.html</filename>
    <member kind="variable">
      <type>constexpr version_type</type>
      <name>jsn::version</name>
      <anchorfile>group__jitsuen__version.html</anchorfile>
      <anchor>ga388fa63f6639fe9a92973535f548a719</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>jitsuen_codename</name>
    <title>codename</title>
    <filename>group__jitsuen__codename.html</filename>
    <member kind="variable">
      <type>constexpr char const  *</type>
      <name>jsn::codename</name>
      <anchorfile>group__jitsuen__codename.html</anchorfile>
      <anchor>gaa289ee8afda44499a68bcedc1310cf48</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="page">
    <name>changelog</name>
    <title>Changelog</title>
    <filename>changelog.html</filename>
    <docanchor file="changelog.html" title="/__w/jitsuen/jitsuen/doc/changelog.md">md__2____w_2jitsuen_2jitsuen_2doc_2changelog</docanchor>
    <docanchor file="changelog.html" title="Writing the changelog">changelog-writing</docanchor>
  </compound>
  <compound kind="page">
    <name>contributing</name>
    <title>Contributing</title>
    <filename>contributing.html</filename>
    <docanchor file="contributing.html" title="/__w/jitsuen/jitsuen/doc/contributing.md">md__2____w_2jitsuen_2jitsuen_2doc_2contributing</docanchor>
  </compound>
  <compound kind="page">
    <name>license</name>
    <title>License</title>
    <filename>license.html</filename>
    <docanchor file="license.html" title="/__w/jitsuen/jitsuen/doc/license.md">md__2____w_2jitsuen_2jitsuen_2doc_2license</docanchor>
  </compound>
  <compound kind="page">
    <name>setup</name>
    <title>Installation</title>
    <filename>setup.html</filename>
    <docanchor file="setup.html" title="/__w/jitsuen/jitsuen/doc/setup.md">md__2____w_2jitsuen_2jitsuen_2doc_2setup</docanchor>
    <docanchor file="setup.html" title="Application">setup-application</docanchor>
    <docanchor file="setup.html" title="Command line">setup-command-line</docanchor>
    <docanchor file="setup.html" title="Kernel interface">setup-interface</docanchor>
    <docanchor file="setup.html" title="CPM">setup-cpm</docanchor>
    <docanchor file="setup.html" title="FetchContent">setup-fetchcontent</docanchor>
    <docanchor file="setup.html" title="Installed package">setup-install</docanchor>
    <docanchor file="setup.html" title="First program">setup-first</docanchor>
  </compound>
  <compound kind="page">
    <name>testing</name>
    <title>Testing JITSUEN</title>
    <filename>testing.html</filename>
    <docanchor file="testing.html" title="/__w/jitsuen/jitsuen/doc/testing.md">md__2____w_2jitsuen_2jitsuen_2doc_2testing</docanchor>
    <docanchor file="testing.html" title="Running the tests">testing-run</docanchor>
    <docanchor file="testing.html" title="CMake options">testing-options</docanchor>
    <docanchor file="testing.html" title="Test layout">testing-layout</docanchor>
  </compound>
  <compound kind="page">
    <name>tutorial</name>
    <title>Tutorial</title>
    <filename>tutorial.html</filename>
    <docanchor file="tutorial.html" title="/__w/jitsuen/jitsuen/doc/tutorial.md">md__2____w_2jitsuen_2jitsuen_2doc_2tutorial</docanchor>
    <docanchor file="tutorial.html" title="Processing function">tutorial-process</docanchor>
    <docanchor file="tutorial.html" title="Description">tutorial-description</docanchor>
    <docanchor file="tutorial.html" title="Export">tutorial-export</docanchor>
    <docanchor file="tutorial.html" title="Testing a kernel">tutorial-testing</docanchor>
    <docanchor file="tutorial.html" title="Kernels without input">tutorial-generator</docanchor>
    <docanchor file="tutorial.html" title="Instruction sets">tutorial-isa</docanchor>
    <docanchor file="tutorial.html" title="Loading a kernel">tutorial-loading</docanchor>
  </compound>
  <compound kind="page">
    <name>index</name>
    <title>Introduction</title>
    <filename>index.html</filename>
  </compound>
</tagfile>
